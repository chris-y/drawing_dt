/*
** $PROJECT: binary.datatype
**
** $VER: subs.c 39.1 (11.02.95)
**
** by
**
** Stefan Ruppert , Windthorststraße 5 , 65439 Flörsheim , GERMANY
**
** (C) Copyright 1995
** All Rights Reserved !
**
** $HISTORY:
**
** 11.02.95 : 039.001 : initial
*/

#include "classbase.h"
#include <stdarg.h>

/* -------------------------- support functions --------------------------- */

VARARGS68K ULONG notifyAttrChanges (Class *cl, Object *obj, void *ginfo, ULONG flags, ...) {
	struct ClassBase *cb = (struct ClassBase *)cl->cl_UserData;
	ULONG res;
	va_list args;
	va_startlinear(args, flags);
	res = DoMethod(obj, OM_NOTIFY, va_getlinearva(args, struct TagItem *), ginfo, flags);
	va_end(args);
	return res;
}

VARARGS68K ULONG setSuperAttrs (Class *cl, Object *obj, void *ginfo, ...) {
	struct ClassBase *cb = (struct ClassBase *)cl->cl_UserData;
	ULONG res;
	va_list args;
	va_startlinear(args, ginfo);
	res = DoSuperMethod(cl,obj, OM_SET, va_getlinearva(args, struct TagItem *), ginfo);
	va_end(args);
	return res;
}

VARARGS68K ULONG setAttrs(Class *cl, Object * obj, void *ginfo, ...) {
	struct ClassBase *cb = (struct ClassBase *)cl->cl_UserData;
	ULONG res;
	va_list args;
	va_startlinear(args, ginfo);
	res = DoMethod(obj, OM_SET, va_getlinearva(args, struct TagItem *), ginfo);
	va_end(args);
	return res;
}

VARARGS68K ULONG updateAttrs(Class *cl, Object * obj, void *ginfo, ...) {
	struct ClassBase *cb = (struct ClassBase *)cl->cl_UserData;
	ULONG res;
	va_list args;
	va_startlinear(args, ginfo);
	res = DoMethod(obj, OM_UPDATE, va_getlinearva(args, struct TagItem *), ginfo);
	va_end(args);
	return res;
}

/* ----------------------- async method invokation ------------------------ */

VARARGS68K ULONG DoAsyncMethod(Class *cl, Object *obj, Msg msg, ...) {
	//struct ClassBase *cb = (struct ClassBase *)cl->cl_UserData;
	ULONG res;
	va_list args;
	va_startlinear(args, msg);
	res = DoAsyncMethodA(cl, obj, msg, va_getlinearva(args, struct TagItem *));
	va_end(args);
	return res;
}

struct AsyncMethodMsg {
	struct Message amm_ExecMessage;
	Object *amm_Object;
	Msg amm_Msg;
	struct ClassBase *amm_ClassBase;
};

ULONG DoAsyncMethodA (Class *cl, Object *obj, Msg msg, struct TagItem *tagList) {
	//Class *cl = OCLASS(obj);
	struct ClassBase *cb = (struct ClassBase *)cl->cl_UserData;
	struct AsyncMethodMsg amsg;
	struct Process *proc = NULL;
	struct MsgPort *mport;
	ULONG retval = FALSE;

	mport = CreateMsgPort();
	if (mport) {
		amsg.amm_Object = obj;
		amsg.amm_Msg    = msg;
		amsg.amm_ClassBase = cb;

		amsg.amm_ExecMessage.mn_Node.ln_Type = NT_MESSAGE;
		amsg.amm_ExecMessage.mn_ReplyPort    = mport;

		proc = CreateNewProcTags(
			NP_Entry,	asyncmethodfunc,
			(tagList) ? TAG_MORE : TAG_IGNORE, tagList,
			TAG_DONE);
		if (proc) {
			D(bug("sending object : %lx, msg : %lx\n",obj,msg));

			PutMsg(&proc->pr_MsgPort,&amsg.amm_ExecMessage);
			WaitPort(mport);
			retval = TRUE;
		}

		DeleteMsgPort(mport);
	}
	return((ULONG) proc);
}

#undef IExec

ULONG asyncmethodfunc (void) {
	struct Process *proc;
	Object *obj;
	Msg msg;
	struct AsyncMethodMsg *amsg;
	struct ExecIFace *IExec = (struct ExecIFace *)(*(struct ExecBase **)4)->MainInterface;
	struct ClassBase *cb;

	proc = (struct Process *)FindTask(NULL);
	WaitPort(&proc->pr_MsgPort);
	amsg = (struct AsyncMethodMsg *)GetMsg(&proc->pr_MsgPort);
	obj = amsg->amm_Object;
	msg = amsg->amm_Msg;
	cb = amsg->amm_ClassBase;
	ReplyMsg(&amsg->amm_ExecMessage);

	D(bug("recieved object : %lx, msg : %lx\n",obj,msg));

	return DoMethodA(obj,msg);
}
