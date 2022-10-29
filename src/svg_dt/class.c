/*
** File:        class.c
** Description: svg.datatype class dispatcher
**
** OpenAmiga.org
**  This file is part of the OpenAmiga "2D structured art datatype superclass"
**
** For more information look at:
**   http://openamiga.org/?function=viewproject&projectid=51
**
*/


#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include "class.h"
#include "svgtiny.h"

uint32 ClassDispatch (Class *cl, Object *o, Msg msg);

Class *initDTClass (struct ClassBase *libBase)
{
	struct ExecIFace *IExec = libBase->IExec;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	Class *cl = NULL;
	libBase->SuperClassBase = IExec->OpenLibrary("datatypes/drawing.datatype", 53);
	if (libBase->SuperClassBase) {
		cl = IIntuition->MakeClass(libBase->libNode.lib_Node.ln_Name, DRAWINGDTCLASS, NULL, 0, 0);
		if (cl) {
			cl->cl_Dispatcher.h_Entry = (HOOKFUNC)ClassDispatch;
			cl->cl_UserData = (uint32)libBase;
			IIntuition->AddClass(cl);
		} else {
			IExec->CloseLibrary(libBase->SuperClassBase);
		}
	}
	return libBase->DTClass = cl;
}

BOOL freeDTClass (struct ClassBase *libBase)
{
	struct ExecIFace *IExec = libBase->IExec;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	Class *cl = libBase->DTClass;
	BOOL res = TRUE;
	if (cl) {
		res = IIntuition->FreeClass(cl);
	}
	if (res) {
		IExec->CloseLibrary(libBase->SuperClassBase);
	}
	return res;
}

static int32 ConvertSVG (Class *cl, Object *o, BPTR file);
static int32 GetSVG (Class *cl, Object *o, struct TagItem *tags);

uint32 ClassDispatch (Class *cl, Object *o, Msg msg)
{
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct ExecIFace *IExec = libBase->IExec;
	struct DOSIFace *IDOS = libBase->IDOS;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	uint32 ret;

	IExec->DebugPrintF("[svg.dt] Method ID %lx, Object %lx\n", msg->MethodID, o);

	switch (msg->MethodID) {
		case OM_NEW:
			ret = IIntuition->IDoSuperMethodA(cl, o, msg);
			if (ret) {
				int32 error;
				error = GetSVG(cl, (Object *)ret, ((struct opSet *)msg)->ops_AttrList);
				if (error != OK) {
					IIntuition->ICoerceMethod(cl, (Object *)ret, OM_DISPOSE);
					ret = (uint32)NULL;
					IDOS->SetIoErr(error);
				}
			}
		break;

		case DTM_WRITE:
			// check if native format should be used
			if (((struct dtWrite *)msg)->dtw_Mode == DTWM_RAW) {
				ret = FALSE;
			} else {
				ret = IIntuition->IDoSuperMethodA(cl, o, msg);
			}


		default:
			ret = IIntuition->IDoSuperMethodA(cl, o, msg);
		break;

	}

	return ret;
}

static int32 ConvertSVG (Class *cl, Object *o, BPTR file)
{
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	struct DataTypesIFace *IDataTypes = libBase->IDataTypes;
	struct DOSIFace *IDOS = libBase->IDOS;
	struct ExecIFace *IExec = libBase->IExec;
	int32 error = OK;
	int32 level = 0;
	
	struct svgtiny_diagram *diagram = NULL;
	svgtiny_code code;
	struct ExamineData *exdata;
	APTR buffer;
	ULONG fill, stroke;
	ULONG size, status;
	unsigned int i, j;

	struct ddtSize ddts;
	struct ddtAttr ddta;
	struct ddtPolygon ddtp;

	if((exdata = IDOS->ExamineObjectTags(EX_FileHandleInput, file, TAG_DONE))) {
		size = (ULONG)exdata->FileSize;
		IDOS->FreeDosObject(DOS_EXAMINEDATA, exdata);
	} else {
		return ERROR_NO_FREE_STORE;
	}

	buffer = IExec->AllocVecTags(size,
				AVT_ClearWithValue, 0,
				TAG_DONE);
	if(!buffer)	return(ERROR_NO_FREE_STORE);

	IDOS->ChangeFilePosition(file, 0, OFFSET_BEGINNING);
	status = IDOS->Read(file, buffer, size);
	
	diagram = svgtiny_create();
	if(!diagram) {
		IExec->FreeVec(buffer);
		return(ERROR_NO_FREE_STORE);
	}

	code = svgtiny_parse(diagram, buffer, size, "", 1000, 1000);

	IExec->FreeVec(buffer);

	if(code != svgtiny_OK) {
		return(DTERROR_COULDNT_OPEN);
	}

	ddts.MethodID = DDTM_SETSIZE;
	ddts.ddts_Left = 0.0;
	ddts.ddts_Right = (float)diagram->width;
	ddts.ddts_Top = 0.0;
	ddts.ddts_Bottom = (float)diagram->height;

	IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddts);

	for (i = 0; i != diagram->shape_count; i++) {
		if (diagram->shape[i].fill == svgtiny_TRANSPARENT)
			fill = DDTA_TRANSPARENT;
		else fill = diagram->shape[i].fill;

		if (diagram->shape[i].stroke == svgtiny_TRANSPARENT)
			stroke = DDTA_TRANSPARENT;
		else stroke = diagram->shape[i].stroke;

		if (diagram->shape[i].stroke_width == 0) stroke = DDTA_TRANSPARENT;

//		IExec->DebugPrintF("width: %ld, colour: %lx\n", diagram->shape[i].stroke_width, diagram->shape[i].stroke);

		ddta.MethodID = DDTM_ADDATTR;
		ddta.ddta_Type = DDTA_COLOURS;
		ddta.ddta_Data = stroke;
		ddta.ddta_Data2 = fill;

		IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddta);

		if (diagram->shape[i].path) {
			for (j = 0; j != diagram->shape[i].path_length; ) {
				switch ((int) diagram->shape[i].path[j]) {
					case svgtiny_PATH_MOVE:
						ddtp.MethodID = DDTM_ADDPOLY;
						ddtp.ddtp_Type = DDTP_MOVETO;
						ddtp.ddtp_PosX = diagram->shape[i].path[j + 1];
						ddtp.ddtp_PosY = diagram->shape[i].path[j + 2];
						IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);
						j += 3;
					break;
					case svgtiny_PATH_CLOSE:
						ddtp.MethodID = DDTM_ADDPOLY;
						ddtp.ddtp_Type = DDTP_CLOSE;
						IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);
						j += 1;
					break;
					case svgtiny_PATH_LINE:
						ddtp.MethodID = DDTM_ADDPOLY;
						ddtp.ddtp_Type = DDTP_LINE;
						ddtp.ddtp_PosX = diagram->shape[i].path[j + 1];
						ddtp.ddtp_PosY = diagram->shape[i].path[j + 2];
						IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);
						j += 3;
					break;
					case svgtiny_PATH_BEZIER:
						ddtp.MethodID = DDTM_ADDPOLY;
						ddtp.ddtp_Type = DDTP_BEZIER;
						ddtp.ddtp_PosX = diagram->shape[i].path[j + 1];
						ddtp.ddtp_PosY = diagram->shape[i].path[j + 2];
						ddtp.ddtp_PosX2 = diagram->shape[i].path[j + 3];
						ddtp.ddtp_PosY2 = diagram->shape[i].path[j + 4];
						ddtp.ddtp_PosX3 = diagram->shape[i].path[j + 5];
						ddtp.ddtp_PosY3 = diagram->shape[i].path[j + 6];
						IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);
						j += 7;
					break;
					default:
						j += 1;
				}
			}

			ddtp.MethodID = DDTM_ADDPOLY;
			ddtp.ddtp_Type = DDTP_END;

			IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);

		} else if (diagram->shape[i].text) {
			// not supported yet
		}
	}

	IDataTypes->SetDTAttrs(o, NULL, NULL,
		DTA_NominalHoriz,	diagram->width,
		DTA_NominalVert,	diagram->height,
		DTA_ErrorLevel,		&level,
		DTA_ErrorNumber,	&error,
		TAG_END);

	if(diagram) svgtiny_free(diagram);

	return error;
}

static int32 GetSVG (Class *cl, Object *o, struct TagItem *tags)
{
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct UtilityIFace *IUtility = libBase->IUtility;
	struct DataTypesIFace *IDataTypes = libBase->IDataTypes;
	char *filename;
	int32 srctype;
	int32 error = ERROR_OBJECT_NOT_FOUND;
	BPTR file = (BPTR)NULL;

	filename = (char *)IUtility->GetTagData(DTA_Name, (uint32)"Untitled", tags);

	IDataTypes->GetDTAttrs(o,
		DTA_Handle,			&file,
		DTA_SourceType,		&srctype,
		TAG_END);

	/* Do we have everything we need? */
	if (file && srctype == DTST_FILE) {
		error = ConvertSVG(cl, o, file);
	}

	if(srctype == DTST_RAM) error = OK;

	return error;
}

