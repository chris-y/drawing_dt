/*
 * dr2d.datatype by Chris Young,
 * including code by Fredrik Wikstrom
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include "class.h"
#include "iff_dr2d.h"

uint32 ClassDispatch (Class *cl, Object *o, Msg msg);

Class *initDTClass (struct ClassBase *libBase) {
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

BOOL freeDTClass (struct ClassBase *libBase) {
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

//static int32 WriteDR2D (Class *cl, Object *o, struct dtWrite *msg);
static int32 ConvertDR2D (Class *cl, Object *o, BPTR file);
static int32 GetDR2D (Class *cl, Object *o, struct TagItem *tags);

uint32 ClassDispatch (Class *cl, Object *o, Msg msg) {
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct ExecIFace *IExec = libBase->IExec;
	struct DOSIFace *IDOS = libBase->IDOS;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	uint32 ret;

	IExec->DebugPrintF("dr2d.dt Method %lx\n",msg->MethodID);

	switch (msg->MethodID) {

		case OM_NEW:
			ret = IIntuition->IDoSuperMethodA(cl, o, msg);
			if (ret) {
				int32 error;
				error = GetDR2D(cl, (Object *)ret, ((struct opSet *)msg)->ops_AttrList);
				if (error != OK) {
					IIntuition->ICoerceMethod(cl, (Object *)ret, OM_DISPOSE);
					ret = (uint32)NULL;
					IDOS->SetIoErr(error);
				}
			}
			break;

		default:
			ret = IIntuition->IDoSuperMethodA(cl, o, msg);
			break;

	}

	return ret;
}

static int32 ConvertDR2D (Class *cl, Object *o, BPTR file) {
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	struct DataTypesIFace *IDataTypes = libBase->IDataTypes;
	struct IFFParseIFace *IIFFParse = libBase->IIFFParse;
	int32 error = OK;
	int32 level = 0;
	ULONG len = 0;
	struct ddtSize ddts;
	struct ddtAttr ddta;
	struct ddtPolygon ddtp;
	struct drhd_struct drhd;
	struct ContextNode *cn = NULL;
	struct IFFHandle *iffh = IIFFParse->AllocIFF();

	/* Some reasonable values in case there's no DRHD chunk */
	drhd.XLeft = 0.0;
	drhd.XRight = 100.0;
	drhd.YTop = 0.0;
	drhd.YBot = 100.0;

	iffh->iff_Stream = file;
	IIFFParse->InitIFFasDOS(iffh);
	if(IIFFParse->OpenIFF(iffh, IFFF_READ)) return OK; /* TODO: error code */

	/* Should we collect the DRHD chunk instead? */
	if(IIFFParse->StopChunk(iffh, ID_DR2D, ID_DRHD)) return OK; /* TODO: error code */

	if(IIFFParse->StopChunk(iffh, ID_DR2D, ID_ATTR)) return OK; /* TODO: error code */
	if(IIFFParse->StopChunk(iffh, ID_DR2D, ID_CPLY)) return OK; /* TODO: error code */
	if(IIFFParse->StopChunk(iffh, ID_DR2D, ID_OPLY)) return OK; /* TODO: error code */
	if(IIFFParse->StopChunk(iffh, ID_DR2D, ID_CMAP)) return OK; /* TODO: error code */

	while(1) {
		ULONG ifferr = 0;

		ifferr = IIFFParse->ParseIFF(iffh, IFFPARSE_SCAN);
		if(ifferr == IFFERR_EOC) continue;
			else if(ifferr) break;	
	
		cn = IIFFParse->CurrentChunk(iffh);

		if((cn) && (cn->cn_Type == ID_DR2D)) {
			switch(cn->cn_ID) {
				case ID_DRHD:
					len = IIFFParse->ReadChunkBytes(iffh, &drhd, sizeof(struct drhd_struct));

					ddts.MethodID = DDTM_SETSIZE;
					ddts.ddts_Left = drhd.XLeft;
					ddts.ddts_Right = drhd.XRight;
					ddts.ddts_Top = drhd.YTop;
					ddts.ddts_Bottom = drhd.YBot;

					IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddts);
				break;


				default:
				break;
			}
		}
	}

#if 0
	ddta.MethodID = DDTM_ADDATTR;
	ddta.ddta_Type = DDTA_COLOURS;
	ddta.ddta_Data = 0xffff0000; /* red */
	ddta.ddta_Data2 = 0xff00ff00; //DDTA_TRANSPARENT; /* no fill    */

	IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddta);

	ddtp.MethodID = DDTM_ADDPOLY;
	ddtp.ddtp_Type = DDTP_MOVETO;
	ddtp.ddtp_PosX = 0.0;
	ddtp.ddtp_PosY = 0.0;

	IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);

	ddtp.MethodID = DDTM_ADDPOLY;
	ddtp.ddtp_Type = DDTP_LINE;
	ddtp.ddtp_PosX = 100.0;
	ddtp.ddtp_PosY = 10.0;

	IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);

	ddtp.MethodID = DDTM_ADDPOLY;
	ddtp.ddtp_Type = DDTP_LINE;
	ddtp.ddtp_PosX = 50.0;
	ddtp.ddtp_PosY = 100.0;

	IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);

	ddtp.MethodID = DDTM_ADDPOLY;
	ddtp.ddtp_Type = DDTP_CLOSE;
	ddtp.ddtp_PosX = 0.0;
	ddtp.ddtp_PosY = 0.0;
#endif

	IIntuition->IDoSuperMethodA(cl, o, (APTR) &ddtp);
	IDataTypes->SetDTAttrs(o, NULL, NULL,
		DTA_NominalHoriz,	100, /* this should come from DRHD */
		DTA_NominalVert,	100, /* this should come from DRHD */
		DTA_ErrorLevel,		&level,
		DTA_ErrorNumber,	&error,
		TAG_END);

	IIFFParse->CloseIFF(iffh);
	IIFFParse->FreeIFF(iffh);

	return error;
}

static int32 GetDR2D (Class *cl, Object *o, struct TagItem *tags) {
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
		error = ConvertDR2D(cl, o, file);
	}
	return error;
}

