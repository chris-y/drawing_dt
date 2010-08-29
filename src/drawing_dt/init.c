#include <exec/exec.h>
#include <proto/exec.h>
#include <dos/dos.h>
#include <exec/types.h>
#include <intuition/classes.h>
#include <intuition/classusr.h>
#include <stdarg.h>

#include "classbase.h"

struct Interface *INewlib;
struct ExecIFace *IExec;

/* Version Tag */
#include "drawing.datatype_rev.h"
#define LIBNAME "drawing.datatype"

CONST UBYTE
#ifdef __GNUC__
__attribute__((used))
#endif
verstag[] = VERSTAG;

/*
 * The system (and compiler) rely on a symbol named _start which marks
 * the beginning of execution of an ELF file. To prevent others from 
 * executing this library, and to keep the compiler/linker happy, we
 * define an empty _start symbol here.
 *
 * On the classic system (pre-AmigaOS4) this was usually done by
 * moveq #0,d0
 * rts
 *
 */
int32 _start(void);

int32 _start(void)
{
    /* If you feel like it, open DOS and print something to the user */
    return 100;
}


/* Open the library */
STATIC struct Library *libOpen(struct LibraryManagerInterface *Self, ULONG version)
{
    struct ClassBase *cb = (struct ClassBase *)Self->Data.LibBase; 

    if (version > VERSION)
    {
        return NULL;
    }

    /* Add any specific open code here 
       Return 0 before incrementing OpenCnt to fail opening */

    /* Add up the open count */
    cb->cb_Lib.lib_OpenCnt++;
    return (struct Library *)cb;

}


/* Close the library */
STATIC APTR libClose(struct LibraryManagerInterface *Self)
{
    struct ClassBase *cb = (struct ClassBase *)Self->Data.LibBase;
    /* Make sure to undo what open did */


    /* Make the close count */
    ((struct Library *)cb)->lib_OpenCnt--;

    return 0;
}


static int openDTLibs (struct ClassBase *cb);
static void closeDTLibs (struct ClassBase *cb);

/* Expunge the library */
STATIC BPTR libExpunge(struct LibraryManagerInterface *Self)
{
    /* If your library cannot be expunged, return 0 */
    BPTR result = (BPTR)NULL;
    struct ClassBase *cb = (struct ClassBase *)Self->Data.LibBase;
    if (cb->cb_Lib.lib_OpenCnt == 0)
    {
	    result = cb->cb_SegList;

		FreeClass(cb->cb_Class);

//		DLClose(cb->cb_elfh, cb->cb_cairo_so);
//		InitSHLibs(cb->cb_elfh, FALSE);

		closeDTLibs(cb);

        Remove(&cb->cb_Lib.lib_Node);
        DeleteLibrary(&cb->cb_Lib);
    }
    else
    {
        result = (BPTR)NULL;
        cb->cb_Lib.lib_Flags |= LIBF_DELEXP;
    }
    return result;
}

/* The ROMTAG Init Function */
STATIC struct Library * libInit (struct Library *LibraryBase, BPTR seglist, struct Interface *exec)
{
    struct ClassBase *cb = (struct ClassBase *)LibraryBase;

    cb->cb_Lib.lib_Node.ln_Type = NT_LIBRARY;
    cb->cb_Lib.lib_Node.ln_Pri  = 0;
    cb->cb_Lib.lib_Node.ln_Name = LIBNAME;
    cb->cb_Lib.lib_Flags        = LIBF_SUMUSED|LIBF_CHANGED;
    cb->cb_Lib.lib_Version      = VERSION;
    cb->cb_Lib.lib_Revision     = REVISION;
    cb->cb_Lib.lib_IdString     = VSTRING;

	IExec = (struct ExecIFace *)exec;
    cb->cb_SegList = seglist;

	if (openDTLibs(cb)) {
		GetSegListInfoTags(cb->cb_SegList, GSLI_ElfHandle, &cb->cb_elfh, TAG_DONE);
		if(!cb->cb_elfh) return FALSE;

//		InitSHLibs(cb->cb_elfh, TRUE);
//		cb->cb_cairo_so = DLOpen(cb->cb_elfh, "libcairo.so", NULL);

		cb->cb_Class = initClass(cb);
		if (cb->cb_Class) {
			return (struct Library *)cb;
		}
	}
	closeDTLibs(cb);

	return NULL;
}

static int openDTLibs (struct ClassBase *cb) {
	BPTR seg = 0;

	IntuitionBase = OpenLibrary("intuition.library", 51);
	if (!IntuitionBase) return FALSE;
	IIntuition = (struct IntuitionIFace *)GetInterface(IntuitionBase, "main", 1, NULL);
	if (!IIntuition) return FALSE;

	GfxBase = OpenLibrary("graphics.library", 51);
	if (!GfxBase) return FALSE;
	IGraphics = (struct GraphicsIFace *)GetInterface(GfxBase, "main", 1, NULL);
	if (!IGraphics) return FALSE;
	
	DOSBase = OpenLibrary("dos.library", 51);
	if (!DOSBase) return FALSE;
	IDOS = (struct DOSIFace *)GetInterface(DOSBase, "main", 1, NULL);
	if (!IDOS) return FALSE;
	
	UtilityBase = OpenLibrary("utility.library", 51);
	if (!UtilityBase) return FALSE;
	IUtility = (struct UtilityIFace *)GetInterface(UtilityBase, "main", 1, NULL);
	if (!IUtility) return FALSE;

	IFFParseBase = OpenLibrary("iffparse.library", 51);
	if (!IFFParseBase) return FALSE;
	IIFFParse = (struct IFFParseIFace *)GetInterface(IFFParseBase, "main", 1, NULL);
	if (!IIFFParse) return FALSE;
		
	DataTypesBase = OpenLibrary("datatypes.library", 51);
	if (!DataTypesBase) return FALSE;
	IDataTypes = (struct DataTypesIFace *)GetInterface(DataTypesBase, "main", 1, NULL);
	if (!IDataTypes) return FALSE;
	
	NewlibLib = OpenLibrary("newlib.library", 52);
	if (!NewlibLib) return FALSE;
	INewlib = (struct NewlibIFace *)GetInterface(NewlibLib, "main", 1, NULL);
	if (!INewlib) return FALSE;

	ElfBase = OpenLibrary("elf.library", 53);
	if (!ElfBase) return FALSE;
	IElf = (struct ElfIFace *)GetInterface(ElfBase, "main", 1, NULL);
	if (!IElf) return FALSE;

	return TRUE;
}

static void closeDTLibs (struct ClassBase *cb) {
	DropInterface((struct Interface *)IDataTypes);
	CloseLibrary(DataTypesBase);

	DropInterface((struct Interface *)IIFFParse);
	CloseLibrary(IFFParseBase);

	DropInterface((struct Interface *)IUtility);
	CloseLibrary(UtilityBase);

	DropInterface((struct Interface *)IDOS);
	CloseLibrary(DOSBase);

	DropInterface((struct Interface *)IGraphics);
	CloseLibrary(GfxBase);

	DropInterface((struct Interface *)IIntuition);
	CloseLibrary(IntuitionBase);

	DropInterface((struct Interface *)IElf);
	CloseLibrary(ElfBase);

	DropInterface((struct Interface *)INewlib);
	CloseLibrary(NewlibLib);
}

/* ------------------- Manager Interface ------------------------ */
/* These are generic. Replace if you need more fancy stuff */
STATIC LONG _manager_Obtain(struct LibraryManagerInterface *Self)
{
    return Self->Data.RefCount++;
}

STATIC ULONG _manager_Release(struct LibraryManagerInterface *Self)
{
    return Self->Data.RefCount--;
}

/* Manager interface vectors */
STATIC CONST APTR lib_manager_vectors[] =
{
    (APTR)_manager_Obtain,
    (APTR)_manager_Release,
    NULL,
    NULL,
    (APTR)libOpen,
    (APTR)libClose,
    (APTR)libExpunge,
    NULL,
    (APTR)-1
};

/* "__library" interface tag list */
STATIC CONST struct TagItem lib_managerTags[] =
{
    { MIT_Name,        (Tag)"__library"       },
    { MIT_VectorTable, (Tag)lib_manager_vectors },
    { MIT_Version,     1                        },
    { TAG_DONE,        0                        }
};

/* ------------------- Library Interface(s) ------------------------ */

Class *_DTClass_ObtainEngine(struct Interface *Self) {
	struct ClassBase *cb = (struct ClassBase *)Self->Data.LibBase;
	return cb->cb_Class;
}

STATIC CONST APTR main_vectors[] =
{
    (APTR)_manager_Obtain,
    (APTR)_manager_Release,
    NULL,
    NULL,
    (APTR)_DTClass_ObtainEngine,
    (APTR)-1
};

/* Uncomment this line (and see below) if your library has a 68k jump table */
/* extern APTR VecTable68K[]; */

STATIC CONST struct TagItem mainTags[] =
{
    { MIT_Name,        (Tag)"main" },
    { MIT_VectorTable, (Tag)main_vectors },
    { MIT_Version,     1 },
    { TAG_DONE,        0 }
};

STATIC CONST CONST_APTR libInterfaces[] =
{
    lib_managerTags,
    mainTags,
    NULL
};

STATIC CONST struct TagItem libCreateTags[] =
{
    { CLT_DataSize,    sizeof(struct ClassBase) },
    { CLT_InitFunc,    (Tag)libInit },
    { CLT_Interfaces,  (Tag)libInterfaces},
    /* Uncomment the following line if you have a 68k jump table */
    /* { CLT_Vector68K, (Tag)VecTable68K }, */
    {TAG_DONE,         0 }
};


/* ------------------- ROM Tag ------------------------ */
CONST struct Resident lib_res
#ifdef __GNUC__
__attribute__((used))
#endif
=
{
    RTC_MATCHWORD,
    (struct Resident *)&lib_res,
    (APTR)(&lib_res + 1),
    RTF_NATIVE|RTF_AUTOINIT, /* Add RTF_COLDSTART if you want to be resident */
    VERSION,
    NT_LIBRARY, /* Make this NT_DEVICE if needed */
    0, /* PRI, usually not needed unless you're resident */
    LIBNAME,
    VSTRING,
    (APTR)libCreateTags
};

