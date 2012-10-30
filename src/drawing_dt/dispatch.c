/*
** drawing.datatype
*/

#include "class.h"
#include <math.h>
#include <graphics/rpattr.h>
#include <graphics/gfxmacros.h>

#define G(o)               ((struct Gadget *)(o))
#define GPR(msg)           ((struct gpRender *)(msg))
#define SET(msg)           ((struct opSet *)(msg))
#define WRMSG(msg)         ((struct dtWrite *)(msg))
#define DRMSG(msg)         ((struct dtDraw *)(msg))
#define FRBOX(msg)         ((struct dtFrameBox *)(msg))
#define TRG(msg)           ((struct dtTrigger *)(msg))
#define SMSG(msg)          ((struct dtbSearch *)(msg))
#define GSMSG(msg)         ((struct dtbGetString *)(msg))

#define AREA_SIZE 25000

ULONG addattr(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtAttr *ddta);
ULONG addpoly(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtPolygon *ddtp);
ULONG setsize(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtSize *ddts);

struct DrawingData {
	struct IBox domain;
	struct ddtHeader ddth;
	struct MinList datalist;
};

struct ddtObject {
	struct MinNode ddtNode;
	ULONG Type;
	void *objstruct;
};

struct bez_point {
	float x;
	float y;
};

#define DDTT_ATTR 1
#define DDTT_POLY 2

#define BDF_SHOWASCII         (1<<0)
#define BDF_ALLOCATED         (1<<1)
#define BDF_DISPLAYWRAP       (1<<2)
#define BDF_NEEDLAYOUT        (1<<3)
#define BDF_NEEDRENDERING     (1<<4)

const ULONG methods[] = {
	OM_NEW,
	OM_DISPOSE,
	OM_GET,
	OM_SET,
	OM_UPDATE,
	GM_LAYOUT,
	GM_RENDER,
	DTM_WRITE,
//	DTM_PRINT,
//	DTM_DRAW,
	DTM_FRAMEBOX,
	~0
};

Class *initClass (struct ClassBase *libBase) {
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	Class *cl;
	D(bug("init drawing.datatype !\n"));
	cl = MakeClass("drawing.datatype", "datatypesclass", NULL, sizeof(struct DrawingData), 0);
	if (cl) {
		cl->cl_Dispatcher.h_Entry = (HOOKFUNC)dispatch;
		cl->cl_UserData = (ULONG)libBase;
		AddClass(cl);
	}
	return libBase->DTClass = cl;
}

/* --------------------------- class dispatcher --------------------------- */

ULONG dispatch(Class *cl, Object *obj, Msg msg) {
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct ExecIFace *IExec = libBase->IExec;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	struct DrawingData *dd = INST_DATA(cl,obj);
	ULONG retval = 0;

	/* method ids are in intuition/classusr.h */
	DebugPrintF("drawing.dt Method %lx\n",msg->MethodID);

	switch (msg->MethodID) {
		case OM_NEW:
			{
				Object *newobj;
				if ((newobj = (Object *) IDoSuperMethodA(cl,obj,msg)))
				{
					dd = INST_DATA(cl,newobj);
					NewMinList(&dd->datalist);
	
					setattrs(cl,newobj,(struct opSet *) msg);
		
					retval = (ULONG) newobj;
	//				setSuperAttrs(cl,newobj,NULL,GA_RelSpecial,TRUE,TAG_DONE);
	//				((struct ExtGadget *) newobj)->MoreFlags = GMORE_SCROLLRASTER;
/*
					} else  * something was going wrong, thus dispose myself *
					{
						D(bug("binary.datatype error : %ld\n",IoErr()));
						CoerceMethod(cl,(Object *) retval,OM_DISPOSE);
					}
*/
				}
			}
		break;

		case OM_DISPOSE:
		{
			struct ddtObject *node;
			struct ddtObject *nnode;

			node = (struct ddtObject *)GetHead((struct List *)&dd->datalist);

			do
			{
				nnode=(struct ddtObject *)GetSucc((struct Node *)node);

				FreeVec(node->objstruct);
				Remove((struct Node *)node);
				FreeVec(node);
			}while((node=nnode));
		}
/*
			if (bd->bd_Buffer && (bd->bd_Flags & BDF_ALLOCATED))
				FreeMem(bd->bd_Buffer,bd->bd_BufferLen);
	
			if (bd->bd_LineBuffer && bd->bd_LineBufferLen)
				FreeMem(bd->bd_LineBuffer,bd->bd_LineBufferLen);
	
			if (bd->bd_Font)
				CloseFont(bd->bd_Font);
*/
			retval = IDoSuperMethodA(cl,obj,msg);
			break;
		case OM_UPDATE:
		case OM_SET:
		{
			struct opGet *msg2 = (struct opGet *)msg;
			DebugPrintF("  setattr %lx\n",msg2->opg_AttrID);
		}

			retval = setattrs(cl,obj,(struct opSet *) msg);
/*
				if (bd->bd_Flags & BDF_NEEDLAYOUT)
				{
					DoMethod(obj,GM_LAYOUT,((struct opSet *) msg)->ops_GInfo,TRUE);
					bd->bd_Flags &= ~BDF_NEEDLAYOUT;
				}
	
			* Pass the attributes to the super class and force a refresh
			 * if we need it *
*/
			if ((retval += IDoSuperMethodA (cl, obj, msg)) && (OCLASS (obj) == cl))
			{
				struct RastPort *rp;
	
				/* Get a pointer to the rastport */
				if ((rp = ObtainGIRPort (((struct opSet *) msg)->ops_GInfo)))
				{
					DB(("update calls GM_RENDER\n"));
	
					/* Force a redraw */
					DoMethod(obj,GM_RENDER,((struct opSet *) msg)->ops_GInfo,rp,GREDRAW_REDRAW);
	
					/* Release the temporary rastport */
					ReleaseGIRPort (rp);
				}
	
				if (msg->MethodID == OM_UPDATE)
					DoMethod(obj,OM_NOTIFY,SET(msg)->ops_AttrList,SET(msg)->ops_GInfo,0);
	
				retval = 0;
			}
			break;
		case OM_GET:
		{
			struct opGet *msg2 = (struct opGet *)msg;
			DebugPrintF("  getattr %lx\n",msg2->opg_AttrID);

			if (!(retval = getattr(cl,obj,(struct opGet *) msg)))
				retval = IDoSuperMethodA(cl,obj,msg);
			break;
		}
		case GM_LAYOUT:
			/* Tell everyone that we are busy doing things */
			notifyAttrChanges (cl, obj, ((struct gpLayout *) msg)->gpl_GInfo, 0,
									 GA_ID,       G(obj)->GadgetID,
									 DTA_Busy,    TRUE,
									 TAG_DONE);
	
			/* Let the super-class partake */
			retval = IDoSuperMethodA (cl, obj, msg);
	
			retval += layout(libBase, cl, obj, (struct gpLayout *) msg);
	
			break;
		case GM_RENDER:
			retval = render(libBase, cl, obj, (struct gpRender *)msg);
		break;

		case DDTM_SETSIZE:
			retval = setsize(libBase, cl, obj, (struct ddtPolygon *)msg);
		break;

		case DDTM_ADDATTR:
			retval = addattr(libBase, cl, obj, (struct ddtAttr *)msg);
		break;

		case DDTM_ADDPOLY:
			retval = addpoly(libBase, cl, obj, (struct ddtPolygon *)msg);
		break;

/*
		case DTM_WRITE:
			switch (WRMSG(msg)->dtw_Mode)
			{
			case DTWM_RAW:
				D(bug("dtWrite Rawmode : filehandle %lx !\n",WRMSG(msg)->dtw_FileHandle));
				D(bug("attrs at : %lx\n",WRMSG(msg)->dtw_AttrList));
				D({
						struct TagItem *tstate = WRMSG(msg)->dtw_AttrList;
						struct TagItem *tag;
	
						while ((tag = NextTagItem(&tstate)))
							bug("{%08lx,%ld}\n",tag->ti_Tag,tag->ti_Data);
				  });
	
				Write(WRMSG(msg)->dtw_FileHandle,bd->bd_Buffer,bd->bd_BufferLen);
				retval = 1;
				break;
			default:
				retval = IDoSuperMethodA(cl,obj,msg);
			}
			break;
		case DTM_PRINT:
			{
				union printerIO *pio = ((struct dtPrint *) msg)->dtp_PIO;
				STRPTR ptr;
				STRPTR buf;
				LONG len;
				ULONG num = 0;
	
				ptr = &bd->bd_Buffer[0];
	
				if ((buf = AllocVec(bd->bd_LineBufferLen,MEMF_ANY)))
				{
					pio->ios.io_Command = CMD_WRITE;
					pio->ios.io_Data    = buf;
	
					while (ptr < bd->bd_BufferEnd && pio->ios.io_Error  == 0)
					{
						len = formatline(libBase,bd,&ptr,buf,num);
	
						if (len > 0)
						{
							buf[len] = '\n';
							pio->ios.io_Length = len + 1;
							DoIO((struct IORequest *) &pio->ios);
						}
						num += bd->bd_BytesPerLine;
					}
					FreeVec(buf);
				}
			}
			break;
*/
/*
		case DTM_FRAMEBOX:
			{
				ULONG ux,uy;
				ULONG w,h;
				retval = 0;
	
				if (GetDTAttrs(obj,DTA_TotalVert   ,&h,
										DTA_TotalHoriz  ,&w,
										DTA_VertUnit    ,&uy,
										DTA_HorizUnit   ,&ux,
										TAG_DONE) == 4)
				{
					if (FRBOX(msg)->dtf_FrameInfo)
					{
						FRBOX(msg)->dtf_FrameInfo->fri_Dimensions.Height = h * uy;
						FRBOX(msg)->dtf_FrameInfo->fri_Dimensions.Width  = w * ux;
						FRBOX(msg)->dtf_FrameInfo->fri_Dimensions.Depth  = 1;
						FRBOX(msg)->dtf_FrameInfo->fri_Flags             = FIF_SCROLLABLE;
						retval = 1;
					}
				}
			}
			break;
*/	
		default:
			retval = IDoSuperMethodA(cl,obj,msg);
	}

	return(retval);
}

ULONG getattr(Class *cl,Object *obj,struct opGet *msg) {
	struct DrawingData *dd = INST_DATA(cl,obj);
	ULONG *storage = msg->opg_Storage;

	switch (msg->opg_AttrID) {
		case DDTA_Header:
			*storage = (ULONG) &dd->ddth;
		break;

/*
		case DTA_TextFont:
			*storage = (ULONG) bd->bd_Font;
			break;
		case DTA_TextAttr:
			*storage = (ULONG) &bd->bd_TextAttr;
			break;
		case DTA_Methods:
			*storage = (ULONG) methods;
			break;
		case BDTA_Buffer:
			*storage = (ULONG) bd->bd_Buffer;
			break;
		case BDTA_BufferLen:
			*storage = (ULONG) bd->bd_BufferLen;
			break;
		case BDTA_BytesPerLine:
			*storage = (ULONG) bd->bd_BytesPerLine;
			break;
		case BDTA_DisplayHex:
			*storage = (ULONG) bd->bd_DisplayHex;
			break;
		case BDTA_ShowASCII:
			*storage = (ULONG) ((bd->bd_Flags & BDF_SHOWASCII) == BDF_SHOWASCII);
			break;
		case BDTA_DisplayWrap:
			*storage = (ULONG) ((bd->bd_Flags & BDF_DISPLAYWRAP) == BDF_DISPLAYWRAP);
			break;
*/
		default:
			return(0);
	}
	return(1);
}

ULONG setattrs (Class *cl, Object *obj, struct opSet *msg) {
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct UtilityIFace *IUtility = libBase->IUtility;
	struct DrawingData *dd = INST_DATA(cl,obj);

	struct TagItem *tstate = msg->ops_AttrList;
	struct TagItem *tag;

	ULONG retval = 0;
	ULONG tidata;

	while ((tag = NextTagItem(&tstate))) {
		tidata = tag->ti_Data;

		DB(("tag : {0x%08lx,0x%08lx}\n",tag->ti_Tag,tidata));
		retval++;
/*
		switch (tag->ti_Tag) {

	ULONG *storage = msg->opg_Storage;

	switch (msg->opg_AttrID) {
//			case DDTA_Left:
//				dd->ddth.ddth_XLeft = tidata;
//			break;
			default:
				retval--;
		}
*/
	}

	DB(("setattrs retval : %ld\n",retval));
	return(retval);
}

ULONG setsize(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtSize *ddts) {
	struct ExecIFace *IExec = libBase->IExec;
	struct ddtObject *ddto;
	struct DrawingData *dd = INST_DATA(cl,obj);

	dd->ddth.ddth_XLeft = ddts->ddts_Left;
	dd->ddth.ddth_YTop = ddts->ddts_Top;
	dd->ddth.ddth_XRight = ddts->ddts_Right;
	dd->ddth.ddth_YBot = ddts->ddts_Bottom;

	return 0;
}

ULONG addattr(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtAttr *ddta) {
	struct ExecIFace *IExec = libBase->IExec;
	struct ddtObject *ddto;
	struct DrawingData *dd = INST_DATA(cl,obj);

	ddto = (struct ddtObject *)AllocVec(sizeof(struct ddtObject), MEMF_CLEAR);
	AddTail((struct List *)&dd->datalist,(struct Node *)ddto);
	ddto->Type = DDTT_ATTR;
	ddto->objstruct = AllocVec(sizeof(struct ddtAttr), MEMF_CLEAR);
	CopyMem(ddta, ddto->objstruct, sizeof(struct ddtAttr));

	return 0;
}

ULONG addpoly(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtPolygon *ddtp) {
	struct ExecIFace *IExec = libBase->IExec;
	struct ddtObject *ddto;
	struct DrawingData *dd = INST_DATA(cl,obj);

	ddto = (struct ddtObject *)AllocVec(sizeof(struct ddtObject), MEMF_CLEAR);
	AddTail((struct List *)&dd->datalist,(struct Node *)ddto);
	ddto->Type = DDTT_POLY;

	ddto->objstruct = AllocVec(sizeof(struct ddtPolygon), MEMF_CLEAR);
	CopyMem(ddtp, ddto->objstruct, sizeof(struct ddtPolygon));

	return 0;
}

void bezier(struct ClassBase *libBase, struct bez_point *a, struct bez_point *b,
	struct bez_point *c, struct bez_point *d, double t, struct bez_point *p) {

    p->x = pow((1 - t), 3) * a->x + 3 * t * pow((1 -t), 2) * b->x + 3 * (1-t) * pow(t, 2)* c->x + pow (t, 3)* d->x;
    p->y = pow((1 - t), 3) * a->y + 3 * t * pow((1 -t), 2) * b->y + 3 * (1-t) * pow(t, 2)* c->y + pow (t, 3)* d->y;
}

ULONG render(struct ClassBase *libBase, Class * cl, Object * obj, struct gpRender *gpr) {
	struct ExecIFace *IExec = libBase->IExec;
	struct GraphicsIFace *IGraphics = libBase->IGraphics;

	struct DrawingData *dd = INST_DATA(cl,obj);
	struct RastPort *rp = gpr->gpr_RPort;
	struct IBox *domain = &dd->domain; // = gpr->gpr_GInfo->gi_Domain;

	struct ddtObject *node;
	struct ddtObject *nnode;
	struct ddtAttr *ddta = NULL;
	struct ddtPolygon *ddtp;

	APTR areabuf, tmprasbuf;
	BOOL deallocarea = FALSE;

	if(!rp->AreaInfo)
	{
		areabuf = AllocVec(AREA_SIZE, MEMF_PRIVATE | MEMF_CLEAR);
		rp->AreaInfo = AllocVec(sizeof(struct AreaInfo), MEMF_PRIVATE | MEMF_CLEAR);
		if((!areabuf) || (!rp->AreaInfo)) return 0; // should this be an error code?
		InitArea(rp->AreaInfo, areabuf, AREA_SIZE/5);

		tmprasbuf = AllocVec(domain->Width * domain->Height, MEMF_PRIVATE | MEMF_CLEAR);
		rp->TmpRas = AllocVec(sizeof(struct TmpRas), MEMF_PRIVATE | MEMF_CLEAR);
		if((!tmprasbuf) || (!rp->TmpRas)) return 0; // error code?
		InitTmpRas(rp->TmpRas, tmprasbuf, domain->Width * domain->Height);

		deallocarea = TRUE;
	}

	ULONG fg_colour = DDTA_TRANSPARENT;
	ULONG fill_colour = DDTA_TRANSPARENT;

	struct bez_point start_p, cur_p, p_a, p_b, p_c, p_r;
	double t = 0.0;

	/* These won't handle flipped co-ordinates */
	float XScale = (float)(domain->Width) / (dd->ddth.ddth_XRight - dd->ddth.ddth_XLeft);
	float YScale = (float)(domain->Height) / (dd->ddth.ddth_YBot - dd->ddth.ddth_YTop);

	DebugPrintF("scale factor: %lf,%lf\n",XScale, YScale);

	/* some random initialisation to ensure we can see what is going on */
	SetRPAttrs(rp,
		   RPTAG_APenColor, 0xffffffff,
		   TAG_DONE);

	RectFill(rp, domain->Left, domain->Top, domain->Width + domain->Left,
			domain->Height + domain->Top);

	SetRPAttrs(rp,
		   RPTAG_APenColor, 0xff000000,
		   TAG_DONE);

	node = (struct ddtObject *)GetHead((struct List *)&dd->datalist);

	do
	{
		nnode=(struct ddtObject *)GetSucc((struct Node *)node);

		DebugPrintF("%ld:\n",node->Type);
		switch(node->Type)
		{
			case DDTT_ATTR:
				ddta = (struct ddtAttr *)node->objstruct;

				switch(ddta->ddta_Type) {
					case DDTA_COLOURS:
						fg_colour = ddta->ddta_Data;
						fill_colour = ddta->ddta_Data2;
						BNDRYOFF(rp);

						if (ddta->ddta_Data2 != DDTA_TRANSPARENT) {
							SetRPAttrs(rp,
								RPTAG_APenColor, fill_colour,
		   						TAG_DONE);
							if (ddta->ddta_Data != DDTA_TRANSPARENT)
								SetRPAttrs(rp,
									RPTAG_OPenColor, fg_colour,
		   							TAG_DONE);
						} else {
							SetRPAttrs(rp,
								RPTAG_APenColor, fg_colour,
		   						TAG_DONE);
						}
					break;

					default:
					break;
				}
			break;

			case DDTT_POLY:
				ddtp = (struct ddtPolygon *)node->objstruct;
				DebugPrintF("  %ld,%ld\n",(ULONG)ddtp->ddtp_PosX,(ULONG)ddtp->ddtp_PosY);
				DebugPrintF("  scaled: %lf,%lf\n",(XSCALE(ddtp->ddtp_PosX)),(YSCALE(ddtp->ddtp_PosY)));
				switch(ddtp->ddtp_Type)
				{
					case DDTP_MOVETO:
						if (fill_colour != DDTA_TRANSPARENT) {
							AreaMove(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
									 (WORD)(YSCALE(ddtp->ddtp_PosY)));
						} else {
							Move(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
									 (WORD)(YSCALE(ddtp->ddtp_PosY)));
						}
						start_p.x = ddtp->ddtp_PosX;
						start_p.y = ddtp->ddtp_PosY;
						cur_p.x = ddtp->ddtp_PosX;
						cur_p.y = ddtp->ddtp_PosY;
					break;

					case DDTP_LINE:
						if (fill_colour != DDTA_TRANSPARENT) {
							AreaDraw(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
									 (WORD)(YSCALE(ddtp->ddtp_PosY)));
						} else {
							Draw(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
									 (WORD)(YSCALE(ddtp->ddtp_PosY)));
						}
						cur_p.x = ddtp->ddtp_PosX;
						cur_p.y = ddtp->ddtp_PosY;
					break;

					case DDTP_CLOSE:
						if (fill_colour != DDTA_TRANSPARENT) {
							AreaEnd(rp);
							BNDRYOFF(rp);
						} else {
							Draw(rp, (WORD)(XSCALE(start_p.x)),
									 (WORD)(YSCALE(start_p.y)));
						}
						cur_p.x = start_p.x;
						cur_p.y = start_p.y;
					break;

					case DDTP_BEZIER:
						p_a.x = ddtp->ddtp_PosX;
						p_a.y = ddtp->ddtp_PosY;
						p_b.x = ddtp->ddtp_PosX2;
						p_b.y = ddtp->ddtp_PosY2;
						p_c.x = ddtp->ddtp_PosX3;
						p_c.y = ddtp->ddtp_PosY3;

						for(t = 0.0; t <= 1.0; t += 0.1) {
							bezier(libBase, &cur_p, &p_a, &p_b, &p_c, t, &p_r);
							if (fill_colour != DDTA_TRANSPARENT) {
								if(AreaDraw(rp, (WORD)(XSCALE(p_r.x)),
										(WORD)(YSCALE(p_r.y))) == -1)
									DebugPrintF("AreaDraw: vector list full\n");
							} else {
								Draw(rp, (WORD)(XSCALE(p_r.x)), (WORD)(YSCALE(p_r.y)));
							}
						}
						cur_p.x = p_r.x;
						cur_p.y = p_r.y;
					break;
				}
			break;
		}
	}while((node=nnode));

//	if (GetDTAttrs(obj, DTA_Domain, &domain, TAG_DONE) == 1) {
	DebugPrintF("r %ld %ld %ld %ld\n",domain->Left, domain->Top, domain->Width, domain->Height);
//	}

	if(deallocarea) {
		if(rp->AreaInfo) {
			FreeVec(rp->AreaInfo);
			rp->AreaInfo = NULL;
		}

		if(rp->TmpRas) {
			FreeVec(rp->TmpRas);
			rp->TmpRas = NULL;
		}

		if(areabuf) {
			FreeVec(areabuf);
		}

		if(tmprasbuf) {
			FreeVec(tmprasbuf);
		}
	}
	BNDRYOFF(rp);

	return 0;
}

ULONG layout (struct ClassBase *libBase, Class * cl, Object * obj, struct gpLayout * gpl) {
	struct ExecIFace *IExec = libBase->IExec;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	struct DataTypesIFace *IDataTypes = libBase->IDataTypes;
	struct DTSpecialInfo *si = (struct DTSpecialInfo *)G(obj)->SpecialInfo;
	struct DrawingData *dd = INST_DATA(cl,obj);

	/* Attributes obtained from super-class */
	struct IBox *domain;

	ULONG retval = 0;

	/* Get all the attributes that we are going to need for a successful layout */
	if (GetDTAttrs(obj,DTA_Domain, &domain, TAG_DONE) == 1) {

	DebugPrintF("l %ld %ld %ld %ld\n",domain->Left, domain->Top, domain->Width, domain->Height);

	dd->domain.Left = domain->Left;
	dd->domain.Top = domain->Top;
	dd->domain.Width = domain->Width;
	dd->domain.Height = domain->Height;

	/* Lock the global object data so that nobody else can manipulate it */
	ObtainSemaphore (&(si->si_Lock));

	retval = si->si_TotVert;

	/* We only need to perform layout if we are doing word wrap, or this
	 * is the initial layout call */
	if (gpl->gpl_Initial)
	{
		struct RastPort *rp;

		/* Get a pointer to the rastport */
		if ((rp = ObtainGIRPort (gpl->gpl_GInfo)))
		{
			struct gpRender gpr;

			/* Force a redraw */
			gpr.MethodID   = GM_RENDER;
			gpr.gpr_GInfo  = gpl->gpl_GInfo;
			gpr.gpr_RPort  = rp;
			gpr.gpr_Redraw = GREDRAW_REDRAW;
			DoMethodA (obj, (APTR) &gpr);

			/* Release the temporary rastport */
			ReleaseGIRPort (rp);
		}
	}

		ReleaseSemaphore(&si->si_Lock);


		/* Not aborted, so tell the world of our newest attributes */
		notifyAttrChanges(cl, obj, gpl->gpl_GInfo, 0,
								 GA_ID,                   G(obj)->GadgetID,

/*								 DTA_VisibleVert,         domain->Height / font->tf_YSize,
								 DTA_TotalVert,           retval,
								 DTA_NominalVert,         font->tf_YSize * 25,
								 DTA_VertUnit,            font->tf_YSize,

								 DTA_VisibleHoriz,        domain->Width / font->tf_XSize,
								 DTA_TotalHoriz,          bd->bd_LineBytes,
								 DTA_NominalHoriz,        font->tf_XSize * 80,
								 DTA_HorizUnit,           font->tf_XSize,

*/								 DTA_Title,               "",
								 DTA_Busy,                FALSE,
								 DTA_Sync,                TRUE,
								 TAG_DONE);

	}

	return(retval);
}
