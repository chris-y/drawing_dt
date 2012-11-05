/*
 * svg.datatype
 * (c) Chris Young
 */

#ifndef SVG_CLASS_H
#define SVG_CLASS_H

#include <exec/exec.h>
#include <dos/dos.h>
#include <utility/utility.h>
#include <datatypes/drawingclass.h>

#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/utility.h>
#include <proto/datatypes.h>
#include <proto/graphics.h>
#include <proto/parserutils.h>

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
	struct ParserUtilsIFace *IParserUtils;

	struct Library *DOSBase;
	struct Library *UtilityBase;
	struct Library *IntuitionBase;
	struct Library *DataTypesBase;
	struct Library *GfxBase;
	struct Library *ParserUtilsBase;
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

#endif /* DR2D_CLASS_H */
