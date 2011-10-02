#ifndef DRAWING_CLASS_H
#define DRAWING_CLASS_H

#include <exec/exec.h>
#include <dos/dos.h>
#include <intuition/intuition.h>
#include <graphics/gfx.h>
#include <libraries/iffparse.h>
#include <datatypes/datatypes.h>
#include <datatypes/datatypesclass.h>
#include <datatypes/textclass.h>

#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/utility.h>
#include <proto/intuition.h>
#include <proto/iffparse.h>
#include <proto/graphics.h>
#include <proto/elf.h>
#include <proto/datatypes.h>

#include <string.h>

/* forward declarations for proto.h */
struct ClassBase;
struct BinaryData;
struct dtbGetString;

#include "debug.h"
#include "protos.h"

#include "datatypes/drawingclass.h"

#define XSCALE(v) (v * XScale) + domain->Left
#define YSCALE(v) (v * YScale) + domain->Top

struct ClassBase {
	struct Library libNode;
	uint16 Pad;
	Class *DTClass;
	BPTR SegList;
	Elf32_Handle ElfHandle;
	
	struct ExecIFace *IExec;
	struct DOSIFace *IDOS;
	struct UtilityIFace *IUtility;
	struct IntuitionIFace *IIntuition;
	struct DataTypesIFace *IDataTypes;
	struct GraphicsIFace *IGraphics;
	struct IFFParseIFace *IIFFParse;
	struct ElfIFace *IElf;
	struct Interface *INewlib;

	struct Library *DOSBase;
	struct Library *UtilityBase;
	struct Library *IntuitionBase;
	struct Library *DataTypesBase;
	struct Library *GfxBase;
	struct Library *IFFParseBase;
	struct Library *ElfBase;
	struct Library *NewlibBase;
};

#endif /* DRAWING_CLASS_H */
