/*
** drawing.datatype
*/

/* ------------------------------- include -------------------------------- */

#include "classbase.h"
#include <cairo/cairo.h>
#include <graphics/rpattr.h>

/* ------------------------------- defines -------------------------------- */

#define G(o)               ((struct Gadget *)(o))
#define GPR(msg)           ((struct gpRender *)(msg))
#define SET(msg)           ((struct opSet *)(msg))
#define WRMSG(msg)         ((struct dtWrite *)(msg))
#define DRMSG(msg)         ((struct dtDraw *)(msg))
#define FRBOX(msg)         ((struct dtFrameBox *)(msg))
#define TRG(msg)           ((struct dtTrigger *)(msg))
#define SMSG(msg)          ((struct dtbSearch *)(msg))
#define GSMSG(msg)         ((struct dtbGetString *)(msg))

/* ---------------------------- instance data ----------------------------- */

struct DrawingData
{

};

#define BDF_SHOWASCII         (1<<0)
#define BDF_ALLOCATED         (1<<1)
#define BDF_DISPLAYWRAP       (1<<2)
#define BDF_NEEDLAYOUT        (1<<3)
#define BDF_NEEDRENDERING     (1<<4)

/* ---------------------------- constant data ----------------------------- */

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
	~0};

/* ------------------------------ init class ------------------------------ */

Class *initClass (struct ClassBase *cb) {
	Class *cl;

	D(bug("init drawing.datatype !\n"));
	cl = MakeClass("drawing.datatype", "datatypesclass", NULL, sizeof(struct DrawingData), 0);
	if (cl) {
		cl->cl_Dispatcher.h_Entry = (HOOKFUNC)dispatch;
		cl->cl_UserData = (ULONG)cb;
		AddClass(cl);
	}
	return(cl);
}

/* --------------------------- class dispatcher --------------------------- */

ULONG dispatch(Class *cl, Object *obj, Msg msg) {
	struct ClassBase *cb = (struct ClassBase *)cl->cl_UserData;
	struct DrawingData *dd = INST_DATA(cl,obj);
	ULONG retval = 0;

/* method ids are in intuition/classusr.h */
DebugPrintF("drawing.dt Method %lx\n",msg->MethodID);

	switch (msg->MethodID) {
		case OM_NEW:
			{
				Object *newobj;
				if ((newobj = (Object *) DoSuperMethodA(cl,obj,msg)))
				{
					dd = INST_DATA(cl,newobj);	
	
					setattrs(cl,newobj,(struct opSet *) msg);
		
					/* if no buffer is provided , get the handle from the superclass
						and load the file in the buffer */
/* probably don't need this as subclass should handle it
					if (!bd->bd_Buffer)
					{
						BPTR fh;
						ULONG type;
						LONG num;
	
						if (((num = GetDTAttrs((Object *) newobj,DTA_Handle     ,&fh,
																			 DTA_SourceType ,&type,
																			 TAG_DONE)) == 2) && fh)
						{
							struct FileInfoBlock *fib;
	
							D(bug("type : %ld\n",type));
	
							switch (type)
							{
							case DTST_FILE:
								if ((fib = AllocDosObject(DOS_FIB,NULL)))
								{
									if (ExamineFH(fh,fib) && fib->fib_Size > 0)
									{
										if ((bd->bd_Buffer = AllocMem(fib->fib_Size,MEMF_ANY)))
										{
											bd->bd_Flags |= BDF_ALLOCATED;
											bd->bd_BufferLen = fib->fib_Size;
											bd->bd_BufferEnd = &bd->bd_Buffer[fib->fib_Size];
											Seek(fh,0,OFFSET_BEGINNING);
											Read(fh,bd->bd_Buffer,bd->bd_BufferLen);
										}
									}
								}
								FreeDosObject(DOS_FIB,fib);
								if (!NameFromFH(fh,bd->bd_Name,sizeof(bd->bd_Name)))
									strcpy(bd->bd_Name,"unknown");
								break;
							case DTST_RAM:
								strcpy(bd->bd_Name,"RAM");
								break;
							default:
								D(bug("not supported SourceType : %ld\n",type));
							}
	
						}
					}
					if (bd->bd_Buffer)
					{
*/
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
/*
			if (bd->bd_Buffer && (bd->bd_Flags & BDF_ALLOCATED))
				FreeMem(bd->bd_Buffer,bd->bd_BufferLen);
	
			if (bd->bd_LineBuffer && bd->bd_LineBufferLen)
				FreeMem(bd->bd_LineBuffer,bd->bd_LineBufferLen);
	
			if (bd->bd_Font)
				CloseFont(bd->bd_Font);
*/
			retval = DoSuperMethodA(cl,obj,msg);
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
			if ((retval += DoSuperMethodA (cl, obj, msg)) && (OCLASS (obj) == cl))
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
				retval = DoSuperMethodA(cl,obj,msg);
			break;
		}
		case GM_LAYOUT:
			/* Tell everyone that we are busy doing things */
			notifyAttrChanges (cl, obj, ((struct gpLayout *) msg)->gpl_GInfo, 0,
									 GA_ID,       G(obj)->GadgetID,
									 DTA_Busy,    TRUE,
									 TAG_DONE);
	
			/* Let the super-class partake */
			retval = DoSuperMethodA (cl, obj, msg);
	
			retval += layout(cb, cl, obj, (struct gpLayout *) msg);
	
			break;
		case GM_RENDER:
			retval = render(cb, cl, obj, (struct gpRender *)msg);

			{
/*
				struct RastPort *rp = GPR(msg)->gpr_RPort;
				struct Rectangle rect;
				struct IBox *domain;
				ULONG x,y;
				ULONG ux,uy;
				ULONG py,px;
				LONG topy,topx,num;
				LONG w,h;
				LONG dx,dy,height;
				LONG chrs;
	
				STRPTR ptr,old;
	
				UBYTE fgpen = 1;
				UBYTE bgpen = 0;
	
				D(bug("draw mode : %lx\n",GPR(msg)->gpr_Redraw));
	
				if (GetDTAttrs(obj,DTA_TopVert     ,&y,
										DTA_TopHoriz    ,&x,
										DTA_VisibleVert ,&h,
										DTA_VisibleHoriz,&w,
										DTA_VertUnit    ,&uy,
										DTA_HorizUnit   ,&ux,
										DTA_Domain      ,&domain,
										TAG_DONE) == 7)
				{
					topy = y;
					topx = x;
	
					height = (h-1) * uy;
	
					rect.MinX = domain->Left;
					rect.MinY = domain->Top;
					rect.MaxX = domain->Left + w * ux - 1;
					rect.MaxY = domain->Top  + h * uy - 1;
	
					SetFont(GPR(msg)->gpr_RPort,bd->bd_Font);
					SetABPenDrMd(rp,fgpen,bgpen,JAM2);
	
					y *= uy;
					x *= ux;
	
					dx = (x - bd->bd_OldX);
					dy = (y - bd->bd_OldY);
	
					bd->bd_OldX = x;
					bd->bd_OldY = y;
	
					if (dx > domain->Width/2 || dx <-domain->Width/2 || bd->bd_Found)
						dx = 0;
	
					if (dy > height/2 || dy < -height/2 || bd->bd_Found)
						dy = 0;
	
					py = 0;
					px = 0;
	
					if (dx || dy)
						ScrollRasterBF(rp,dx,dy,
											rect.MinX,rect.MinY,rect.MaxX,rect.MaxY);
	
					D(bug("dx : %ld , dy : %ld\n",dx,dy));
	
					if (dx == 0)
					{
						if (dy < 0)
							height = -dy;
						else if (dy > 0)
						{
							py = height - dy;
							topy += ((domain->Height / uy) - dy/uy) - 1;
						}
					} else if (dx > 0)
					{
						px = w * ux - dx;
						topx += (w - (dx/ux));
						w = dx/ux;
					} else
					{
						w = (-dx/ux);
					}
	
					num = topy * bd->bd_BytesPerLine;
					ptr = &bd->bd_Buffer[num];
	
					D(bug("py : %ld , height : %ld , topy : %ld\n",py,height,topy));
	
					for (; py <= height && ptr < bd->bd_BufferEnd ; py += rp->TxHeight)
					{
						if (SetSignal(0,SIGBREAKF_CTRL_C) & SIGBREAKF_CTRL_C)
							break;
	
						old = ptr;
	
						if ((chrs = formatline(cb,bd,&ptr,bd->bd_LineBuffer,num) - topx) > w)
							chrs = w;
	
						if (chrs > 0)
						{
							Move(rp,domain->Left + px,domain->Top + py + rp->TxBaseline);
							Text(rp,&bd->bd_LineBuffer[topx],chrs);
	
							if (bd->bd_Found >= old && bd->bd_Found <= ptr)
							{
								SetDrMd(rp,COMPLEMENT);
								RectFill(rp,domain->Left + px,domain->Top + py,domain->Left + px + TextLength(rp,&bd->bd_LineBuffer[topx],chrs) - 1,domain->Top + py + rp->TxHeight - 1);
								SetDrMd(rp,JAM2);
							}
						}
	
						num += bd->bd_BytesPerLine;
					}
					DB(("after rendering !\n"));
				}
*/
			}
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
				retval = DoSuperMethodA(cl,obj,msg);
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
						len = formatline(cb,bd,&ptr,buf,num);
	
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
	
		default:
			retval = DoSuperMethodA(cl,obj,msg);
	}

	return(retval);
}

ULONG getattr(Class *cl,Object *obj,struct opGet *msg) {
	struct DrawingData *dd = INST_DATA(cl,obj);
	ULONG *storage = msg->opg_Storage;

	switch (msg->opg_AttrID) {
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
	struct ClassBase *cb = (struct ClassBase *)cl->cl_UserData;
	struct DrawingData *dd = INST_DATA(cl,obj);

	struct TagItem *tstate = msg->ops_AttrList;
	struct TagItem *tag;

	ULONG retval = 0;
	ULONG tidata;

	while (tag = NextTagItem(&tstate)) {
		tidata = tag->ti_Data;

		DB(("tag : {0x%08lx,0x%08lx}\n",tag->ti_Tag,tidata));
		retval++;

		switch (tag->ti_Tag) {
			default:
				retval--;
		}
	}

	DB(("setattrs retval : %ld\n",retval));
	return(retval);
}

ULONG render(struct ClassBase *cb, Class * cl, Object * obj, struct gpRender *gpr)
{
	struct DrawingData *dd = INST_DATA(cl,obj);
	struct RastPort *rp = gpr->gpr_RPort;
	struct IBox domain = gpr->gpr_GInfo->gi_Domain;

	cairo_surface_t *surface;
	cairo_t *cr;

	DebugPrintF("%ld %ld %ld %ld\n",domain.Left, domain.Top, domain.Width, domain.Height);

	SetRPAttrs(rp,
		   RPTAG_APen, 1,
		   RPTAG_APenColor, 0xFF000000,
		   TAG_DONE);

	RectFill(rp, domain.Left, domain.Top, domain.Width, domain.Height);

	SetRPAttrs(rp,
		   RPTAG_APen, 2,
		   RPTAG_APenColor, 0xFFFFFFFF,
		   TAG_DONE);

	DrawEllipse(rp, (domain.Width - domain.Left) / 2,
				(domain.Height - domain.Top) / 2,
				(domain.Width - domain.Left) / 2,
				(domain.Height - domain.Top) / 2); 

/* libcairo stuff gives linker errors
/SDK/local/newlib/lib/libcairo.so: undefined reference to `IExec'
/SDK/local/newlib/lib/libpthread.so: undefined reference to `IDOS'
****
	surface = cairo_amigaos_surface_create(rp->BitMap);
	cr = cairo_create(surface);

		cairo_set_line_width(cr, 0);
		cairo_rectangle(cr, domain.Left, domain.Top, domain.Width - domain.Left, domain.Height - domain.Top);
		cairo_fill(cr);
		cairo_stroke(cr);

	cairo_destroy(cr);
	cairo_surface_destroy(surface);
*/

	return 0;
}


ULONG layout (struct ClassBase *cb, Class * cl, Object * obj, struct gpLayout * gpl) {

	return 0;

	struct DTSpecialInfo *si = (struct DTSpecialInfo *)G(obj)->SpecialInfo;
	struct DrawingData *dd = INST_DATA(cl,obj);

	/* Attributes obtained from super-class */
	struct IBox *domain;

	ULONG retval = 0;

	ENTERING;

	/* Get all the attributes that we are going to need for a successful layout */
	if (GetDTAttrs(obj,DTA_Domain, &domain, TAG_DONE) == 1) {
		/* Lock the global object data so that nobody else can manipulate it */
		ObtainSemaphore (&(si->si_Lock));

		retval = si->si_TotVert;

		/* We only need to perform layout if we are doing word wrap, or this
		 * is the initial layout call */
		if (gpl->gpl_Initial) { // || (bd->bd_Flags & BDF_DISPLAYWRAP)) {
			const UBYTE displayhexbytes[]   = {0,3,5,9};
			const UBYTE displayasciibytes[] = {1,1,2,4};

//			WORD displayaddr = (bd->bd_BufferLen >= (1<<16)) ? 10 : 6;
			WORD numgroups;
			WORD bytesperline;
			WORD showascii = 0;
			LONG lines;

			/* Compute the lines and columns type information
			si->si_VertUnit  = font->tf_YSize;
			si->si_VisVert   = domain->Height / si->si_VertUnit;
			si->si_TotVert   = lines;

			si->si_HorizUnit = font->tf_XSize;
			si->si_VisHoriz  = domain->Width / font->tf_XSize;
			si->si_TotHoriz  = bd->bd_LineBytes;
*/
			/* Release the global data lock */
			ReleaseSemaphore(&si->si_Lock);

			retval = lines;

			D(bug("after releasesem !\n"));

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
					DoMethodA (obj, (Msg) &gpr);

					/* Release the temporary rastport */
					ReleaseGIRPort (rp);
				}
			}
		} else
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

								 DTA_Title,               bd->bd_Name,
*/								 DTA_Busy,                FALSE,
								 DTA_Sync,                TRUE,
								 TAG_DONE);

	}

	LEAVING;

	return(retval);
}
