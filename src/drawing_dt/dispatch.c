/*
** File:        dispatch.c
** Description: drawing.datatype superclass dispatcher
**
** OpenAmiga.org
**  This file is part of the OpenAmiga "2D structured art datatype superclass"
**
** For more information look at:
**   http://openamiga.org/?function=viewproject&projectid=51
**
*/

#include "class.h"
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <graphics/rpattr.h>
#include <graphics/gfxmacros.h>
#include "../dr2d_dt/include/iff_dr2d.h"

#define G(o)               ((struct Gadget *)(o))
#define GPR(msg)           ((struct gpRender *)(msg))
#define SET(msg)           ((struct opSet *)(msg))

#define AREA_SIZE 25000
#define MAXCOLOURS 256
#define MAXPOINTS 1024
#define IFFH  __builtin_expect(iffh != NULL, 0)
#define RPORT __builtin_expect(rp != NULL, 1)

/* Functions */
ULONG dispatch (Class *cl, Object *obj, Msg msg);
ULONG getattr (Class *cl, Object *obj, struct opGet *msg);
ULONG setattrs (Class *cl, Object *obj, struct opSet *msg);
ULONG layout (struct ClassBase *libBase, Class *cl, Object *obj, struct gpLayout *gpl);
ULONG render(struct ClassBase *libBase, Class *cl, Object *obj, struct gpRender *gpr);
ULONG addattr(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtAttr *ddta);
ULONG addpoly(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtPolygon *ddtp);
ULONG setsize(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtSize *ddts);
ULONG write(struct ClassBase *libBase, Class * cl, Object * obj, struct dtWrite *dtw);
VARARGS68K ULONG notifyAttrChanges (Class *cl, Object *obj, void *ginfo, ULONG flags, ...);


/* Our superclasses' data structure */
struct DrawingData {
	struct IBox domain;
	struct ddtHeader ddth;
	struct MinList datalist;
	char *name;
	APTR mempool;
	struct ColorRegister cm[MAXCOLOURS];
	int numcols;
};

/* A draw list item */
struct ddtObject {
	struct MinNode ddtNode;
	ULONG Type;
	void *objstruct;
};

/* A bezier curve point */
struct bez_point {
	float x;
	float y;
};

#define DDTT_ATTR 1
#define DDTT_POLY 2

const ULONG methods[] = {
	OM_NEW,
	OM_DISPOSE,
	OM_GET,
	OM_SET,
	OM_UPDATE,
	GM_LAYOUT,
	GM_RENDER,
	DTM_WRITE,
	~0
};

Class *initClass (struct ClassBase *libBase)
{
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	Class *cl = MakeClass("drawing.datatype", "datatypesclass",
					NULL, sizeof(struct DrawingData), 0);
	if (cl)
	{
		cl->cl_Dispatcher.h_Entry = (HOOKFUNC)dispatch;
		cl->cl_UserData = (ULONG)libBase;
		AddClass(cl);
	}
	return libBase->DTClass = cl;
}

/*
** Class dispatcher
*/

ULONG dispatch(Class *cl, Object *obj, Msg msg)
{
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct ExecIFace *IExec = libBase->IExec;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	struct DrawingData *dd = INST_DATA(cl,obj);
	ULONG retval = 0;

	switch (msg->MethodID)
	{
		case OM_NEW:
			{
				Object *newobj;
				if ((newobj = (Object *)IDoSuperMethodA(cl, obj, msg)))
				{
					dd = INST_DATA(cl, newobj);
					NewMinList(&dd->datalist);
					dd->mempool = AllocSysObjectTags(ASOT_MEMPOOL,
						ASOPOOL_MFlags, MEMF_PRIVATE | MEMF_CLEAR,
						ASOPOOL_Puddle, 4096,
						ASOPOOL_Threshold, sizeof(struct ddtPolygon),
						TAG_DONE);
	
					setattrs(cl, newobj, (struct opSet *) msg);
		
					retval = (ULONG) newobj;
				}
			}
		break;

		case OM_DISPOSE:
			{
#if 0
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
#endif
				FreeSysObject(ASOT_MEMPOOL, dd->mempool);
			}

			retval = IDoSuperMethodA(cl,obj,msg);
		break;

		case OM_UPDATE:
		case OM_SET:
			retval = setattrs(cl, obj, (struct opSet *) msg);

			if ((retval += IDoSuperMethodA(cl, obj, msg)) && (OCLASS(obj) == cl))
			{
				struct RastPort *rp;
	
				/* Get a pointer to the rastport */
				if ((rp = ObtainGIRPort(((struct opSet *) msg)->ops_GInfo)))
				{
					/* Force a redraw */
					DoMethod(obj, GM_RENDER, ((struct opSet *) msg)->ops_GInfo, rp, GREDRAW_REDRAW);
	
					/* Release the temporary rastport */
					ReleaseGIRPort(rp);
				}
	
				if (msg->MethodID == OM_UPDATE)
					DoMethod(obj,OM_NOTIFY,SET(msg)->ops_AttrList,SET(msg)->ops_GInfo,0);
	
				retval = 0;
			}
		break;

		case OM_GET:
		{
			if (!(retval = getattr(cl, obj, (struct opGet *) msg)))
				retval = IDoSuperMethodA(cl,obj,msg);
			break;
		}

		case GM_LAYOUT:
			/* Tell everyone that we are busy doing things */
			notifyAttrChanges(cl, obj, ((struct gpLayout *) msg)->gpl_GInfo, 0,
									 GA_ID,       G(obj)->GadgetID,
									 DTA_Busy,    TRUE,
									 TAG_DONE);
	
			retval = IDoSuperMethodA (cl, obj, msg);
			retval += layout(libBase, cl, obj, (struct gpLayout *) msg);
	
		break;

		case GM_RENDER:
			retval = render(libBase, cl, obj, (struct gpRender *)msg);
		break;

		/* Set size of the drawing canvas */
		case DDTM_SETSIZE:
			retval = setsize(libBase, cl, obj, (struct ddtSize *)msg);
		break;

		/* Set drawing attributes */
		case DDTM_ADDATTR:
			retval = addattr(libBase, cl, obj, (struct ddtAttr *)msg);
		break;

		/* Draw a polygon */
		case DDTM_ADDPOLY:
			retval = addpoly(libBase, cl, obj, (struct ddtPolygon *)msg);
		break;

		case DTM_WRITE:
			retval = write(libBase, cl, obj, (struct dtWrite *)msg);
		break;

		default:
			//DebugPrintF("Unknown method %lx\n", msg->MethodID);
			retval = IDoSuperMethodA(cl,obj,msg);
		break;
	}

	return(retval);
}

/*
** Get attributes
*/

ULONG getattr(Class *cl, Object *obj, struct opGet *msg)
{
	struct DrawingData *dd = INST_DATA(cl,obj);
	ULONG *storage = msg->opg_Storage;

	switch (msg->opg_AttrID) {
		case DTA_Methods:
			*storage = (ULONG)methods;
		break;
		case DTA_Title:
		case DTA_ObjName:
		case DTA_Name:
			*storage = (ULONG)dd->name;
		break;
		/* Get the drawing.datatype object's header */
		case DDTA_Header:
			*storage = (ULONG) &dd->ddth;
		break;

		default:
			return(0);
		break;
	}
	return(1);
}

/*
** Set object attributes
*/

ULONG setattrs (Class *cl, Object *obj, struct opSet *msg)
{
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct UtilityIFace *IUtility = libBase->IUtility;
	struct DrawingData *dd = INST_DATA(cl,obj);

	struct TagItem *tstate = msg->ops_AttrList;
	struct TagItem *tag;

	ULONG retval = 0;
	ULONG tidata;

	while ((tag = NextTagItem(&tstate))) {
		tidata = tag->ti_Data;
		retval++;

		switch (tag->ti_Tag)
		{
			case DTA_Name:
				dd->name = (char *)tidata;
			break;
			default:
				retval--;
			break;
		}
	}

	return(retval);
}

/*
** Set drawing canvas size
*/

ULONG setsize(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtSize *ddts)
{
	struct DrawingData *dd = INST_DATA(cl,obj);

	dd->ddth.ddth_XLeft = ddts->ddts_Left;
	dd->ddth.ddth_YTop = ddts->ddts_Top;
	dd->ddth.ddth_XRight = ddts->ddts_Right;
	dd->ddth.ddth_YBot = ddts->ddts_Bottom;

	return 0;
}

/*
** Add drawing attributes to the draw list (subclasses)
*/

ULONG addattr(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtAttr *ddta)
{
	struct ExecIFace *IExec = libBase->IExec;
	struct ddtObject *ddto;
	struct DrawingData *dd = INST_DATA(cl,obj);

	ddto = (struct ddtObject *)AllocPooled(dd->mempool, sizeof(struct ddtObject));
	AddTail((struct List *)&dd->datalist,(struct Node *)ddto);
	ddto->Type = DDTT_ATTR;
	ddto->objstruct = AllocPooled(dd->mempool, sizeof(struct ddtAttr));
	CopyMem(ddta, ddto->objstruct, sizeof(struct ddtAttr));

	return 0;
}

/*
** Add a polygon to the draw list (subclasses)
*/

ULONG addpoly(struct ClassBase *libBase, Class * cl, Object * obj, struct ddtPolygon *ddtp)
{
	struct ExecIFace *IExec = libBase->IExec;
	struct ddtObject *ddto;
	struct DrawingData *dd = INST_DATA(cl,obj);

	ddto = (struct ddtObject *)AllocPooled(dd->mempool, sizeof(struct ddtObject));
	AddTail((struct List *)&dd->datalist,(struct Node *)ddto);
	ddto->Type = DDTT_POLY;

	ddto->objstruct = AllocPooled(dd->mempool, sizeof(struct ddtPolygon));
	CopyMem(ddtp, ddto->objstruct, sizeof(struct ddtPolygon));

	return 0;
}

/*
** Get the next co-ordinates for a bezier curve (helper for DDTP_BEZIER)
*/

static void bezier(struct ClassBase *libBase, struct bez_point *a, struct bez_point *b,
	struct bez_point *c, struct bez_point *d, float t, struct bez_point *p)
{
    p->x = pow((1 - t), 3) * a->x + 3 * t * pow((1 -t), 2) * b->x + 3 * (1-t) * pow(t, 2)* c->x + pow (t, 3)* d->x;
    p->y = pow((1 - t), 3) * a->y + 3 * t * pow((1 -t), 2) * b->y + 3 * (1-t) * pow(t, 2)* c->y + pow (t, 3)* d->y;
}

static ULONG findcolour(struct DrawingData *dd, ULONG newcol)
{
	struct ColorRegister *cm = dd->cm;

	ULONG i;
	ULONG colr = 0xFFFFFFFF;
	UBYTE red,grn,blu;

	red = (UBYTE)((newcol & 0x00ff0000) >> 16);
	grn = (UBYTE)((newcol & 0x0000ff00) >> 8);
	blu = (UBYTE)((newcol & 0x000000ff));

	for(i=0;i<dd->numcols;i++)
	{
		if((cm[i].red == red) && (cm[i].green == grn) && (cm[i].blue == blu))
			colr = i;
	}

	return colr;
}

static void addcolour(struct DrawingData *dd, ULONG newcol)
{
	struct ColorRegister *cm = dd->cm;
	ULONG colr = findcolour(dd, newcol);

	if((colr == 0xFFFFFFFF) && (dd->numcols < MAXCOLOURS))
	{
		cm[dd->numcols].red = (UBYTE)((newcol & 0x00ff0000) >> 16);
		cm[dd->numcols].green = (UBYTE)((newcol & 0x0000ff00) >> 8);
		cm[dd->numcols].blue = (UBYTE)((newcol & 0x000000ff));

		dd->numcols++;
	}
}

static int render_object(struct ClassBase *libBase, struct DrawingData *dd, struct RastPort *rp, struct IFFHandle *iffh)
{
	struct ExecIFace *IExec = libBase->IExec;
	struct GraphicsIFace *IGraphics = libBase->IGraphics;
	struct IFFParseIFace *IIFFParse = libBase->IIFFParse;

	struct IBox *domain = &dd->domain;

	struct ddtObject *node;
	struct ddtObject *nnode;
	struct ddtAttr *ddta = NULL;
	struct ddtPolygon *ddtp;

	ULONG fg_colour = DDTA_TRANSPARENT;
	ULONG fill_colour = DDTA_TRANSPARENT;

	struct bez_point start_p, cur_p, p_a, p_b, p_c, p_r;
	float t = 0.0;
	cur_p.x = 0.0;
	cur_p.y = 0.0;
	start_p.x = 0.0;
	start_p.y = 0.0;
	p_r.x = 0.0;
	p_r.y = 0.0;

	union polypt {
		float PolyPoints;
		ULONG val;
	};

	union polypt *poly = NULL;
	USHORT NumPoints;
	long type;

	if(IFFH) {
		poly = AllocVecTags(MAXPOINTS*2, TAG_DONE);
	}

	/* These won't handle flipped co-ordinates */
	float XScale = (float)(domain->Width) / abs(dd->ddth.ddth_XRight - dd->ddth.ddth_XLeft);
	float YScale = (float)(domain->Height) / abs(dd->ddth.ddth_YBot - dd->ddth.ddth_YTop);

	/* flipping would need to be something like this
	 * if(dd->ddth.ddth_XRight < dd->ddth.ddth_XLeft)
	 *	pt = dd->ddth.ddth_XRight - pt;
	 */

	NumPoints = 0;
	type = ID_OPLY;

	/* Iterate through our draw list to plot the object */
	node = (struct ddtObject *)GetHead((struct List *)&dd->datalist);

	do
	{
		nnode=(struct ddtObject *)GetSucc((struct Node *)node);

		switch(node->Type)
		{
			case DDTT_ATTR:
				ddta = (struct ddtAttr *)node->objstruct;

				switch(ddta->ddta_Type) {
					case DDTA_COLOURS:
						fg_colour = ddta->ddta_Data;
						fill_colour = ddta->ddta_Data2;

						if(IFFH) {
							struct attr_struct *attr;
							if(attr = AllocVecTags(sizeof(struct attr_struct),
										AVT_ClearWithValue, 0)) {
								if (fill_colour != DDTA_TRANSPARENT) {
									attr->FillType = FT_COLOR;
									attr->FillValue = findcolour(dd, fill_colour);
								} else {
									attr->FillType = FT_NONE;
								}
								if (fg_colour != DDTA_TRANSPARENT) {
									attr->DashPattern = 1;
									attr->EdgeValue = findcolour(dd, fg_colour);
								} else {
									attr->DashPattern = 0;
								}
								attr->EdgeThick = (float)1.0; /* we don't know this */
								if(!(PushChunk(iffh,0,ID_ATTR,IFFSIZE_UNKNOWN))) {
									WriteChunkBytes(iffh,attr,14);
									PopChunk(iffh);
								}
								FreeVec(attr);
							} else {
								return 0;
							}
						} else {
							BNDRYOFF(rp);
							if (fill_colour != DDTA_TRANSPARENT) {
								SetRPAttrs(rp,
									RPTAG_APenColor, fill_colour,
				   					TAG_DONE);

								if (fg_colour != DDTA_TRANSPARENT) {
									SetRPAttrs(rp,
										RPTAG_OPenColor, fg_colour,
				   						TAG_DONE);
								}
							} else {
								SetRPAttrs(rp,
									RPTAG_APenColor, fg_colour,
			 						TAG_DONE);

								SetRPAttrs(rp,
									RPTAG_OPenColor, DDTA_TRANSPARENT,
				   					TAG_DONE);
							}
						}
					break;

					default:
					break;
				}
			break;

			case DDTT_POLY:
				ddtp = (struct ddtPolygon *)node->objstruct;

				switch(ddtp->ddtp_Type)
				{
					case DDTP_MOVETO:
						if(RPORT) {
							if (fill_colour != DDTA_TRANSPARENT) {
								AreaMove(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
										 (WORD)(YSCALE(ddtp->ddtp_PosY)));
							} else {
								Move(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
										 (WORD)(YSCALE(ddtp->ddtp_PosY)));
							}
						} else {
							poly[NumPoints*2].val = INDICATOR;
							poly[(NumPoints*2)+1].val = IND_MOVETO;
							NumPoints++;
							
							poly[(NumPoints*2)].PolyPoints = IFFXS(ddtp->ddtp_PosX);
							poly[(NumPoints*2)+1].PolyPoints = IFFYS(ddtp->ddtp_PosY);
							NumPoints++;
						}

						start_p.x = ddtp->ddtp_PosX;
						start_p.y = ddtp->ddtp_PosY;
						cur_p.x = ddtp->ddtp_PosX;
						cur_p.y = ddtp->ddtp_PosY;

					break;

					case DDTP_LINE:
						if(RPORT) {
							if (fill_colour != DDTA_TRANSPARENT) {
								AreaDraw(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
										 (WORD)(YSCALE(ddtp->ddtp_PosY)));
							} else if(fg_colour != DDTA_TRANSPARENT) {
								Draw(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
										 (WORD)(YSCALE(ddtp->ddtp_PosY)));
							} else {
								Move(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
										 (WORD)(YSCALE(ddtp->ddtp_PosY)));
							}
						} else {
							poly[(NumPoints*2)].PolyPoints = IFFXS(ddtp->ddtp_PosX);
							poly[(NumPoints*2)+1].PolyPoints = IFFYS(ddtp->ddtp_PosY);
							NumPoints++;
						}
						cur_p.x = ddtp->ddtp_PosX;
						cur_p.y = ddtp->ddtp_PosY;
					break;

					case DDTP_CLOSE:
						if(RPORT) {
							if (fill_colour != DDTA_TRANSPARENT) {
								AreaEnd(rp);
								BNDRYOFF(rp);
							} else if(fg_colour != DDTA_TRANSPARENT) {
								Draw(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
										 (WORD)(YSCALE(ddtp->ddtp_PosY)));
							} else {
								Move(rp, (WORD)(XSCALE(ddtp->ddtp_PosX)),
										 (WORD)(YSCALE(ddtp->ddtp_PosY)));
							}
						} else {
							type = ID_CPLY;
							//write out previous polygon
							if(NumPoints != 0) {
								if(!(PushChunk(iffh,0,type,IFFSIZE_UNKNOWN))) {
									WriteChunkBytes(iffh,&NumPoints,sizeof(USHORT));
									WriteChunkBytes(iffh,poly,NumPoints*2*4);
									PopChunk(iffh);
								}
							}
							NumPoints = 0;
							type = ID_OPLY;
						}
						cur_p.x = start_p.x;
						cur_p.y = start_p.y;
					break;

					case DDTP_END:
						if(IFFH) {
							//write out previous polygon
							if(NumPoints != 0) {
								if(!(PushChunk(iffh,0,type,IFFSIZE_UNKNOWN))) {
									WriteChunkBytes(iffh,&NumPoints,sizeof(USHORT));
									WriteChunkBytes(iffh,poly,NumPoints*2*4);
									PopChunk(iffh);
								}
							}
							NumPoints = 0;
							type = ID_OPLY;
							start_p.x = cur_p.x;
							start_p.y = cur_p.y;
						}
					break;

					case DDTP_BEZIER:
						if(RPORT) {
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
								} else if(fg_colour != DDTA_TRANSPARENT) {
									Draw(rp, (WORD)(XSCALE(p_r.x)), (WORD)(YSCALE(p_r.y)));
								} else {
									Move(rp, (WORD)(XSCALE(p_r.x)), (WORD)(YSCALE(p_r.y)));
								}
							}
						} else {
							poly[NumPoints*2].val = INDICATOR;
							poly[(NumPoints*2)+1].val = IND_CURVE;
							NumPoints++;
							poly[(NumPoints*2)].PolyPoints = IFFXS(cur_p.x);
							poly[(NumPoints*2)+1].PolyPoints = IFFYS(cur_p.y);
							NumPoints++;
							poly[(NumPoints*2)].PolyPoints = IFFXS(ddtp->ddtp_PosX);
							poly[(NumPoints*2)+1].PolyPoints = IFFYS(ddtp->ddtp_PosY);
							NumPoints++;
							poly[(NumPoints*2)].PolyPoints = IFFXS(ddtp->ddtp_PosX2);
							poly[(NumPoints*2)+1].PolyPoints = IFFYS(ddtp->ddtp_PosY2);
							NumPoints++;
							poly[(NumPoints*2)].PolyPoints = IFFXS(ddtp->ddtp_PosX3);
							poly[(NumPoints*2)+1].PolyPoints = IFFYS(ddtp->ddtp_PosY3);
							NumPoints++;
						}
						cur_p.x = ddtp->ddtp_PosX3; //p_r.x;
						cur_p.y = ddtp->ddtp_PosY3; //p_r.y;
					break;
				}
			break;
		}

		if(IFFH) {
			if(NumPoints > ((MAXPOINTS * 2) - 10) )
				break;
		}

	}while((node=nnode));

	if(IFFH) {
		if(NumPoints != 0) {
			if(!(PushChunk(iffh,0,type,IFFSIZE_UNKNOWN))) {
				WriteChunkBytes(iffh,&NumPoints,sizeof(USHORT));
				WriteChunkBytes(iffh,poly,NumPoints*2*4);
				PopChunk(iffh);
			}
		}

		if(poly) FreeVec(poly);
	}

	return 1;
}

ULONG render(struct ClassBase *libBase, Class * cl, Object * obj, struct gpRender *gpr)
{
	struct ExecIFace *IExec = libBase->IExec;
	struct GraphicsIFace *IGraphics = libBase->IGraphics;
	struct LayersIFace *ILayers = libBase->ILayers;

	struct DrawingData *dd = INST_DATA(cl,obj);
	struct RastPort *winrp = gpr->gpr_RPort;
	struct RastPort *rp;
	struct IBox *domain = &dd->domain;

	APTR areabuf = NULL;
	APTR tmprasbuf = NULL;
	BOOL deallocarea = FALSE;

#ifdef OFFSCREENBITMAP
	struct RastPort bmrp;
	InitRastPort(&bmrp);

	bmrp.BitMap = AllocBitMapTags(domain->Width, domain->Height, 32,
			BMATags_Clear, TRUE,
			BMATags_Friend, winrp->BitMap,
			TAG_DONE);

	rp = &bmrp;
#else
	rp = winrp;
#endif

	/* Allocate AreaInfo as we need it to draw */
	if(!rp->AreaInfo)
	{
		areabuf = AllocVecTags(AREA_SIZE,
					AVT_Type, MEMF_PRIVATE,
					AVT_ClearWithValue, 0,
					TAG_DONE);

		rp->AreaInfo = AllocVecTags(sizeof(struct AreaInfo),
					AVT_Type, MEMF_PRIVATE,
					AVT_ClearWithValue, 0,
					TAG_DONE);

		if((!areabuf) || (!rp->AreaInfo)) return 0; // should this be an error code?
		InitArea(rp->AreaInfo, areabuf, AREA_SIZE/5);

		tmprasbuf = AllocVecTags(domain->Width * domain->Height,
					AVT_Type, MEMF_PRIVATE,
					AVT_ClearWithValue, 0,
					TAG_DONE);
					

		rp->TmpRas = AllocVecTags(sizeof(struct TmpRas),
					AVT_Type, MEMF_PRIVATE,
					AVT_ClearWithValue, 0,
					TAG_DONE);

		if((!tmprasbuf) || (!rp->TmpRas)) return 0; // error code?
		InitTmpRas(rp->TmpRas, tmprasbuf, domain->Width * domain->Height);

		deallocarea = TRUE;
	}

	if(rp->Layer) {
		struct Rectangle clip;
		struct Region *reg = NewRegion();

		clip.MinX = domain->Left;
		clip.MinY = domain->Top;
		clip.MaxX = domain->Left + domain->Width;
		clip.MaxY = domain->Top + domain->Height;

		OrRectRegion(reg, &clip);

		reg = InstallClipRegion(rp->Layer, reg);

		if(reg) {
			DisposeRegion(reg);
		}
	}	

	/* Some initialisation to ensure we can see what is going on
	(white background, black pen) */
	SetRPAttrs(rp,
	   RPTAG_APenColor, 0xffffffff,
	   TAG_DONE);

	RectFill(rp, domain->Left, domain->Top, domain->Width + domain->Left,
		domain->Height + domain->Top);

	SetRPAttrs(rp,
	   RPTAG_APenColor, 0xff000000,
	   TAG_DONE);

	/* Draw object */
	ULONG err = render_object(libBase, dd, rp, NULL);


#ifdef OFFSCREENBITMAP
	/* Blit to window */
	BltBitMapTags(BLITA_Width, domain->Width,
				BLITA_Height, domain->Height,
				BLITA_DestX, domain->Left,
				BLITA_DestY, domain->Top,
				BLITA_Source, rp->BitMap,
				BLITA_SrcType, BLITT_BITMAP,
				BLITA_Dest, winrp,
				BLITA_DestType, BLITT_RASTPORT,
				TAG_DONE);
#endif

	/* De-allocate resources */

	if(rp->Layer) {
		struct Region *reg = InstallClipRegion(rp->Layer, NULL);

		if(reg) {
			DisposeRegion(reg);
		}
	}	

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

#ifdef OFFSCREENBITMAP
		if(rp->BitMap) {
			FreeBitMap(rp->BitMap);
		}
#endif
	}
	BNDRYOFF(rp);

	return 0;
}

ULONG write(struct ClassBase *libBase, Class * cl, Object * obj, struct dtWrite *dtw)
{
	struct ExecIFace *IExec = libBase->IExec;
	struct IFFParseIFace *IIFFParse = libBase->IIFFParse;

	struct DrawingData *dd = INST_DATA(cl,obj);
	struct IBox *domain = &dd->domain;
	struct IFFHandle *iffh = NULL;

	struct ddtObject *node;
	struct ddtObject *nnode;
	struct ddtAttr *ddta = NULL;

	ULONG err = 0;

	if((iffh = AllocIFF()))
	{
		iffh->iff_Stream = dtw->dtw_FileHandle;
		InitIFFasDOS(iffh);

	} else {
		return 0;
	}

	if((OpenIFF(iffh,IFFF_WRITE))) return 0;

	if(!(PushChunk(iffh,ID_DR2D,ID_FORM,IFFSIZE_UNKNOWN)))
	{
		if(!(PushChunk(iffh,0,ID_NAME,IFFSIZE_UNKNOWN)))
		{
			WriteChunkBytes(iffh, dd->name, strlen(dd->name));
			WriteChunkBytes(iffh,"\0",1);
			PopChunk(iffh);
		}

		if(!(PushChunk(iffh,0,ID_ANNO,28)))
		{
			WriteChunkBytes(iffh,"Created by drawing.datatype\0",28);
			PopChunk(iffh);
		}

		if(!(PushChunk(iffh,0,ID_DRHD,16)))
		{
			struct drhd_struct drhd;
			drhd.XLeft = (float) 0.0;
			drhd.YTop = (float) 0.0;
			drhd.XRight = (float) domain->Width;
			drhd.YBot = (float) domain->Height;

			WriteChunkBytes(iffh,&drhd,16);
			PopChunk(iffh);
		}

		if(!(PushChunk(iffh,0,ID_DASH,IFFSIZE_UNKNOWN)))
		{
			struct dash_struct dash;
			dash.DashID = 1;
			dash.NumDashes = 0;

			WriteChunkBytes(iffh,&dash,sizeof(struct dash_struct));
			PopChunk(iffh);
		}

		if(!(PushChunk(iffh,0,ID_CMAP,IFFSIZE_UNKNOWN))) {

			/* Iterate through our draw list to find colours */
			node = (struct ddtObject *)GetHead((struct List *)&dd->datalist);

			do {
				nnode=(struct ddtObject *)GetSucc((struct Node *)node);

				if(node->Type == DDTT_ATTR) {
					ddta = (struct ddtAttr *)node->objstruct;

					if(ddta->ddta_Type == DDTA_COLOURS) {
						ULONG fg_colour = ddta->ddta_Data;
						ULONG fill_colour = ddta->ddta_Data2;

						if (ddta->ddta_Data2 != DDTA_TRANSPARENT) {
							addcolour(dd, fill_colour);
						}
						if (ddta->ddta_Data != DDTA_TRANSPARENT) {
							addcolour(dd, fg_colour);
						}
					}
				}
			}while((node=nnode));

			WriteChunkBytes(iffh, dd->cm, 3 * dd->numcols);
			PopChunk(iffh);
		}

		err = render_object(libBase, dd, NULL, iffh);
	}

	if(iffh) CloseIFF(iffh);
	if(iffh) FreeIFF(iffh);

	return err;

}

ULONG notifyAttrChanges (Class *cl, Object *obj, void *ginfo, ULONG flags, ...)
{
	struct ClassBase *libBase = (struct ClassBase *)cl->cl_UserData;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	ULONG res;
	va_list args;
	va_startlinear(args, flags);
	res = DoMethod(obj, OM_NOTIFY, va_getlinearva(args, struct TagItem *), ginfo, flags);
	va_end(args);
	return res;
}

VARARGS68K ULONG layout (struct ClassBase *libBase, Class * cl, Object * obj, struct gpLayout * gpl)
{
	struct ExecIFace *IExec = libBase->IExec;
	struct IntuitionIFace *IIntuition = libBase->IIntuition;
	struct DataTypesIFace *IDataTypes = libBase->IDataTypes;
	struct DTSpecialInfo *si = (struct DTSpecialInfo *)G(obj)->SpecialInfo;
	struct DrawingData *dd = INST_DATA(cl,obj);

	/* Attributes obtained from super-class */
	struct IBox *domain;

	ULONG retval = 0;

	/* Get all the attributes that we are going to need for a successful layout */
	if (GetDTAttrs(obj,DTA_Domain, &domain, TAG_DONE) == 1)
	{
		dd->domain.Left = domain->Left;
		dd->domain.Top = domain->Top;
		dd->domain.Width = domain->Width;
		dd->domain.Height = domain->Height;

		/* Lock the global object data so that nobody else can manipulate it */
		ObtainSemaphore(&(si->si_Lock));

		retval = si->si_TotVert;

		/* We only need to perform layout if this is the initial layout call */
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
							 DTA_Title,               dd->name,
							 DTA_Busy,                FALSE,
							 DTA_Sync,                TRUE,
							 TAG_DONE);

	}

	return(retval);
}
