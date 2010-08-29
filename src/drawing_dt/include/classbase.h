/* ------------------------------- includes ------------------------------- */

#include <exec/types.h>
#include <exec/ports.h>
#include <exec/memory.h>
#include <exec/lists.h>
#include <exec/semaphores.h>
#include <exec/execbase.h>
#include <dos/dos.h>
#include <dos/dosextens.h>
#include <dos/dostags.h>
#include <intuition/classes.h>
#include <intuition/classusr.h>
#include <intuition/cghooks.h>
#include <intuition/gadgetclass.h>
#include <intuition/imageclass.h>
#include <graphics/gfxbase.h>
#include <graphics/gfx.h>
#include <graphics/text.h>
#include <libraries/iffparse.h>
#include <datatypes/datatypes.h>
#include <datatypes/datatypesclass.h>
#include <datatypes/textclass.h>
//#include <dos.h>

#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/iffparse.h>
#include <proto/graphics.h>
#include <proto/utility.h>
#include <proto/elf.h>
#include <proto/datatypes.h>
#include <proto/dtclass.h>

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

/* ------------------------- ClassBase structure -------------------------- */

struct ClassBase
{
	 struct Library               cb_Lib;
	 UWORD                        cb_UsageCnt;
	 struct ExecIFace            *cb_IExec;
	 struct DOSIFace             *cb_IDOS;
	 struct IntuitionIFace       *cb_IIntuition;
	 struct GraphicsIFace        *cb_IGraphics;
	 struct UtilityIFace         *cb_IUtility;
	 struct IFFParseIFace        *cb_IIFFParse;
	 struct DataTypesIFace       *cb_IDataTypes;
	 struct ElfIFace             *cb_IElf;
	 struct Library              *cb_DOSBase;
	 struct Library              *cb_IntuitionBase;
	 struct Library              *cb_GfxBase;
	 struct Library              *cb_UtilityBase;
	 struct Library              *cb_IFFParseBase;
	 struct Library              *cb_ElfBase;
	 struct Library              *cb_DataTypesBase;
	 struct Library 			 *cb_NewlibLib;
	 BPTR                         cb_SegList;
	 Elf32_Handle                 cb_elfh;
	 APTR                         cb_cairo_so;
	 Class                       *cb_Class;
};

/* ---------------------------- library bases ----------------------------- */

//#define IExec                   cb->cb_IExec
#define IDOS                    cb->cb_IDOS
#define IUtility                cb->cb_IUtility
#define IIntuition              cb->cb_IIntuition
#define IIFFParse               cb->cb_IIFFParse
#define IGraphics               cb->cb_IGraphics
#define IDataTypes              cb->cb_IDataTypes
#define IElf                    cb->cb_IElf
#define DOSBase                 cb->cb_DOSBase
#define UtilityBase             cb->cb_UtilityBase
#define IntuitionBase           cb->cb_IntuitionBase
#define IFFParseBase            cb->cb_IFFParseBase
#define GfxBase                 cb->cb_GfxBase
#define DataTypesBase           cb->cb_DataTypesBase
#define ElfBase    	            cb->cb_ElfBase
#define NewlibLib       		cb->cb_NewlibLib
