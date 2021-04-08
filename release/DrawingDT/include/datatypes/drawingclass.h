/*
** File:        drawingclass.h
** Description: drawing.datatype superclass public header
**
** OpenAmiga.org
**  This file is part of the OpenAmiga "2D structured art datatype superclass"
**
** For more information look at:
**   http://openamiga.org/?function=viewproject&projectid=51
**
*/

#ifndef DATATYPES_DRAWINGCLASS_H
#define DATATYPES_DRAWINGCLASS_H

#include <exec/types.h>
#include <datatypes/datatypesclass.h>

#define DRAWINGDTCLASS "drawing.datatype"

/* Structured art */
#define GID_DRAWING        MAKE_ID ('d','r','a','w')

/* Attributes */
#define DDTA_Dummy         (DTA_Dummy + 0x800)
#define DDTA_Header        (DDTA_Dummy + 1)    /* OM_GET */

/* A drawing.datatype header */
struct ddtHeader
{
	float ddth_XLeft;  /* Left X co-ordinate */
	float ddth_YTop;   /* Top Y co-ordinate */
	float ddth_XRight; /* Right X co-ordinate */
	float ddth_YBot;   /* Bottom Y co-ordinate */
};

/* drawing.datatype methods */
#define DDTM_Dummy           (0x800)
#define DDTM_ADDATTR         (0x801)  /* Add an attribute command to the list */
#define DDTM_ADDPOLY         (0x802)  /* Add a polygon to the list */
#define DDTM_SETSIZE         (0x803)  /* Set drawing canvas dimensions */

/* DDTM_SETSIZE */
struct ddtSize
{ 
	ULONG MethodID;    /* DDTM_SETSIZE */
	float ddts_Left;   /* minimum value for left-hand edge */
	float ddts_Right;  /* maximum value for right-hand edge */
	float ddts_Top;    /* top edge */
	float ddts_Bottom; /* bottom edge */
};

/* DDTM_ADDATTR */
struct ddtAttr
{ 
	ULONG MethodID;   /* DDTM_ADDATTR */
	ULONG ddta_Type;  /* see below */
	ULONG ddta_Data;  /* depends on ddta_Type */
	ULONG ddta_Data2;  /* depends on ddta_Type */
};

/* DDTM_ADDPOLY */
struct ddtPolygon
{ 
	ULONG MethodID;   /* DDTM_ADDPOLY */
	ULONG ddtp_Type;  /* see below */
	float ddtp_PosX;  /* X co-ordinate */
	float ddtp_PosY;  /* Y co-ordinate */
	float ddtp_PosX2; /* DDTP_BEZIER only */
	float ddtp_PosY2; /* DDTP_BEZIER only */
	float ddtp_PosX3; /* DDTP_BEZIER only */
	float ddtp_PosY3; /* DDTP_BEZIER only */
};

/* Polygon types */
#define DDTP_LINE   0x0 /* normal polygon point */
#define DDTP_BEZIER 0x1 /* bezier curve */
#define DDTP_MOVETO 0x2 /* create a new sub-polygon */
#define DDTP_CLOSE  0x4 /* last point - close polygon (CPLY) */
#define DDTP_END  0x8   /* end polygon (OPLY) */

/* Attribute types */
#define DDTA_COLOURS   0x0 /* ddta_Data = line colour ARGB
							  ddta_Data2 = fill colour ARGB */

#define DDTA_TRANSPARENT 0x01000000 /* Special transparent colour,
									   for compatibility */
#endif
