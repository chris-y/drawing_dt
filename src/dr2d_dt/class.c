/*
 * dr2d.datatype by Chris Young,
 * including code by Fredrik Wikstrom
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include "class.h"

uint32 ClassDispatch (Class *cl, Object *o, Msg msg);

Class *initDTClass (struct ClassBase *libBase) {
	Class *cl;
	SuperClassLib = IExec->OpenLibrary("datatypes/drawing.datatype", 53);
	if (SuperClassLib) {
		cl = IIntuition->MakeClass(libBase->libNode.lib_Node.ln_Name, DRAWINGDTCLASS, NULL, 0, 0);
		if (cl) {
			cl->cl_Dispatcher.h_Entry = (HOOKFUNC)ClassDispatch;
			cl->cl_UserData = (uint32)libBase;
			IIntuition->AddClass(cl);
		} else {
			IExec->CloseLibrary(SuperClassLib);
		}
	}
	return cl;
}

BOOL freeDTClass (struct ClassBase *libBase, Class *cl) {
	BOOL res = TRUE;
	if (cl) {
		res = IIntuition->FreeClass(cl);
		if (res) {
			IExec->CloseLibrary(SuperClassLib);
		}
	}
	return res;
}

static int32 WriteDR2D (Class *cl, Object *o, struct dtWrite *msg);
static int32 ConvertDR2D (Class *cl, Object *o, BPTR file);
static int32 GetDR2D (Class *cl, Object *o, struct TagItem *tags);

uint32 ClassDispatch (Class *cl, Object *o, Msg msg) {
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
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
	int32 status, error = OK;
	int32 level = 0;
    unsigned char *data = NULL;
    struct FileInfoBlock *fib;
	uint32 x,y;
	struct ddtHeader *ddth;
	struct ddtPolygon ddtp;

	IDataTypes->GetDTAttrs(o, NULL, NULL,
	DDTA_Header,	&ddth,
	TAG_END);

	ddth->ddth_XLeft = 0.0;
	ddth->ddth_XRight = 100.0;
	ddth->ddth_YTop = 0.0;
	ddth->ddth_YBot = 100.0;

	ddtp.MethodID = DDTM_ADDPOLY;
	ddtp.ddtp_Type = DDTP_POINT;
	ddtp.ddtp_PosX = 0.0;
	ddtp.ddtp_PosY = 0.0;

	IIntuition->IDoSuperMethodA(cl, o, &ddtp);

	ddtp.MethodID = DDTM_ADDPOLY;
	ddtp.ddtp_Type = DDTP_POINT;
	ddtp.ddtp_PosX = 100.0;
	ddtp.ddtp_PosY = 100.0;

	IIntuition->IDoSuperMethodA(cl, o, &ddtp);

	IDataTypes->SetDTAttrs(o, NULL, NULL,
	DTA_NominalHoriz,	100,
	DTA_NominalVert,	100,
	DTA_ErrorLevel,	&level,
	DTA_ErrorNumber,	&error,
	TAG_END);

	return error;
}

static int32 GetDR2D (Class *cl, Object *o, struct TagItem *tags) {
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	char *filename;
	int32 srctype;
	int32 error = ERROR_OBJECT_NOT_FOUND;
	BPTR file = (BPTR)NULL;
	uint32 whichpic, *numpics=NULL;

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

