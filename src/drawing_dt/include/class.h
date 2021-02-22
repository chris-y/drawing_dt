/*
** File:        class.h
** Description: drawing.datatype superclass private header
**
** OpenAmiga.org
**  This file is part of the OpenAmiga "2D structured art datatype superclass"
**
** For more information look at:
**   http://openamiga.org/?function=viewproject&projectid=51
**
*/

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
#include <proto/layers.h>
#include <proto/elf.h>
#include <proto/datatypes.h>

#include <string.h>

struct ClassBase;

#include "datatypes/drawingclass.h"

#define XSCALE(v) (v * XScale) + (float)domain->Left
#define YSCALE(v) (v * YScale) + (float)domain->Top

#define IFFXS(v) (v * XScale)
#define IFFYS(v) (v * YScale)


struct Interface *INewlib;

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
	struct LayersIFace *ILayers;
	struct IFFParseIFace *IIFFParse;
	struct ElfIFace *IElf;

	struct Library *DOSBase;
	struct Library *UtilityBase;
	struct Library *IntuitionBase;
	struct Library *DataTypesBase;
	struct Library *GfxBase;
	struct Library *LayersBase;
	struct Library *IFFParseBase;
	struct Library *ElfBase;
	struct Library *NewlibBase;
};

Class *initClass (struct ClassBase *libBase);

#endif /* DRAWING_CLASS_H */
