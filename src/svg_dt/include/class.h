/*
** File:        class.h
** Description: svg.datatype class header
**
** OpenAmiga.org
**  This file is part of the OpenAmiga "2D structured art datatype superclass"
**
** For more information look at:
**   http://openamiga.org/?function=viewproject&projectid=51
**
*/

#ifndef SVG_CLASS_H
#define SVG_CLASS_H

#include <exec/exec.h>
#include <dos/dos.h>
#include <utility/utility.h>
#include <datatypes/drawingclass.h>
#include <parserutils/parserutils.h>

#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/utility.h>
#include <proto/datatypes.h>
#include <proto/graphics.h>

struct Interface *INewlib;

struct ClassBase {
	struct Library libNode;
	uint16 Pad;
	Class *DTClass;
	BPTR SegList;

	struct ExecIFace *IExec;
	struct DOSIFace *IDOS;
	struct UtilityIFace *IUtility;
	struct IntuitionIFace *IIntuition;
	struct DataTypesIFace *IDataTypes;
	struct GraphicsIFace *IGraphics;

	struct Library *DOSBase;
	struct Library *UtilityBase;
	struct Library *IntuitionBase;
	struct Library *DataTypesBase;
	struct Library *GfxBase;
	struct Library *NewlibBase;
	struct Library *SuperClassBase;
};

extern struct Library *SuperClassBase;

Class *initDTClass (struct ClassBase *libBase);
BOOL freeDTClass (struct ClassBase *libBase);

#define OK (0)
#define NOTOK DTERROR_INVALID_DATA
#define ERROR_EOF DTERROR_NOT_ENOUGH_DATA

#define ReadError(C) ((C == -1) ? IDOS->IoErr() : ERROR_EOF)
#define WriteError(C) IDOS->IoErr()

#endif /* SVG_CLASS_H */
