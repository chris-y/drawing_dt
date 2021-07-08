/*
** File:        init.c
** Description: drawing.datatype init code
**
** OpenAmiga.org
**  This file is part of the OpenAmiga "2D structured art datatype superclass"
**
** For more information look at:
**   http://openamiga.org/?function=viewproject&projectid=51
**
*/

#include "class.h"
#include "drawing.datatype_rev.h"
#define LIBNAME "drawing.datatype"

CONST UBYTE USED verstag[] = VERSTAG;

int32 _start(void) {
    /* If you feel like it, open DOS and print something to the user */
    return 100;
}

/* Open the library */
static struct ClassBase *libOpen(struct LibraryManagerInterface *Self, ULONG version) {
    struct ClassBase *libBase = (struct ClassBase *)Self->Data.LibBase; 

	if (version > VERSION) {
		return NULL;
	}

	/* Add any specific open code here 
	   Return 0 before incrementing OpenCnt to fail opening */

	/* Add up the open count */
	libBase->libNode.lib_OpenCnt++;
	libBase->libNode.lib_Flags &= ~LIBF_DELEXP;

	return libBase;
}

/* Close the library */
static BPTR libClose(struct LibraryManagerInterface *Self) {
    struct ClassBase *libBase = (struct ClassBase *)Self->Data.LibBase;
    /* Make sure to undo what open did */

    /* Make the close count */
    libBase->libNode.lib_OpenCnt--;

	if (libBase->libNode.lib_OpenCnt) {
		return ZERO;
	}

	if (libBase->libNode.lib_Flags & LIBF_DELEXP) {
		return (BPTR)Self->LibExpunge();
	}

    return ZERO;
}


static BOOL openDTLibs (struct ClassBase *libBase);
static void closeDTLibs (struct ClassBase *libBase);

/* Expunge the library */
static BPTR libExpunge(struct LibraryManagerInterface *Self) {
    /* If your library cannot be expunged, return 0 */
    BPTR result = ZERO;
    struct ClassBase *libBase = (struct ClassBase *)Self->Data.LibBase;
    if (libBase->libNode.lib_OpenCnt == 0) {
		struct ExecIFace *IExec = libBase->IExec;
		struct IntuitionIFace *IIntuition = libBase->IIntuition;

	    result = libBase->SegList;

		FreeClass(libBase->DTClass);

//		InitSHLibs(libBase->ElfHandle, FALSE);

		closeDTLibs(libBase);

        Remove(&libBase->libNode.lib_Node);
        DeleteLibrary(&libBase->libNode);
    } else {
        result = ZERO;
        libBase->libNode.lib_Flags |= LIBF_DELEXP;
    }
    return result;
}

/* The ROMTAG Init Function */
static struct ClassBase *libInit (struct ClassBase *libBase, BPTR seglist, struct ExecIFace *exec) {
	struct ExecIFace *IExec = exec;

    libBase->libNode.lib_Node.ln_Type = NT_LIBRARY;
    libBase->libNode.lib_Node.ln_Pri  = 0;
    libBase->libNode.lib_Node.ln_Name = LIBNAME;
    libBase->libNode.lib_Flags        = LIBF_SUMUSED|LIBF_CHANGED;
    libBase->libNode.lib_Version      = VERSION;
    libBase->libNode.lib_Revision     = REVISION;
    libBase->libNode.lib_IdString     = VSTRING;

	libBase->IExec = exec;
    libBase->SegList = seglist;

	if (openDTLibs(libBase)) {
		struct DOSIFace *IDOS = libBase->IDOS;
		GetSegListInfoTags(libBase->SegList, GSLI_ElfHandle, &libBase->ElfHandle, TAG_DONE);
		if (libBase->ElfHandle) {
//			InitSHLibs(libBase->ElfHandle, TRUE);

			if (initClass(libBase)) {
				return libBase;
			}
		}
		closeDTLibs(libBase);
	}

	DeleteLibrary(&libBase->libNode);

	return NULL;
}

static BOOL openDTLibs (struct ClassBase *libBase) {
	struct ExecIFace *IExec = libBase->IExec;
	if ((libBase->IntuitionBase = OpenLibrary("intuition.library", 52)) &&
		(libBase->IIntuition = (struct IntuitionIFace *)GetInterface(libBase->IntuitionBase, "main", 1, NULL)) &&
		(libBase->GfxBase = OpenLibrary("graphics.library", 52)) &&
		(libBase->IGraphics = (struct GraphicsIFace *)GetInterface(libBase->GfxBase, "main", 1, NULL)) &&
		(libBase->LayersBase = OpenLibrary("layers.library", 52)) &&
		(libBase->ILayers = (struct LayersIFace *)GetInterface(libBase->LayersBase, "main", 1, NULL)) &&
		(libBase->DOSBase = OpenLibrary("dos.library", 52)) &&
		(libBase->IDOS = (struct DOSIFace *)GetInterface(libBase->DOSBase, "main", 1, NULL)) &&
		(libBase->UtilityBase = OpenLibrary("utility.library", 52)) &&
		(libBase->IUtility = (struct UtilityIFace *)GetInterface(libBase->UtilityBase, "main", 1, NULL)) &&
		(libBase->IFFParseBase = OpenLibrary("iffparse.library", 52)) &&
		(libBase->IIFFParse = (struct IFFParseIFace *)GetInterface(libBase->IFFParseBase, "main", 1, NULL)) &&
		(libBase->DataTypesBase = OpenLibrary("datatypes.library", 52)) &&
		(libBase->IDataTypes = (struct DataTypesIFace *)GetInterface(libBase->DataTypesBase, "main", 1, NULL)) &&
		(libBase->NewlibBase = OpenLibrary("newlib.library", 52)) &&
		(INewlib = GetInterface(libBase->NewlibBase, "main", 1, NULL)) &&
		(libBase->ElfBase = OpenLibrary("elf.library", 53)) &&
		(libBase->IElf = (struct ElfIFace *)GetInterface(libBase->ElfBase, "main", 1, NULL)))
	{
		return TRUE;
	}
	closeDTLibs(libBase);
	return FALSE;
}

static void closeDTLibs (struct ClassBase *libBase) {
	struct ExecIFace *IExec = libBase->IExec;
	DropInterface((struct Interface *)libBase->IDataTypes);
	CloseLibrary(libBase->DataTypesBase);
	DropInterface((struct Interface *)libBase->IIFFParse);
	CloseLibrary(libBase->IFFParseBase);
	DropInterface((struct Interface *)libBase->IUtility);
	CloseLibrary(libBase->UtilityBase);
	DropInterface((struct Interface *)libBase->IDOS);
	CloseLibrary(libBase->DOSBase);
	DropInterface((struct Interface *)libBase->ILayers);
	CloseLibrary(libBase->LayersBase);
	DropInterface((struct Interface *)libBase->IGraphics);
	CloseLibrary(libBase->GfxBase);
	DropInterface((struct Interface *)libBase->IIntuition);
	CloseLibrary(libBase->IntuitionBase);
	DropInterface((struct Interface *)libBase->IElf);
	CloseLibrary(libBase->ElfBase);
	DropInterface((struct Interface *)INewlib);
	CloseLibrary(libBase->NewlibBase);
}

/* ------------------- Manager Interface ------------------------ */
/* These are generic. Replace if you need more fancy stuff */
static LONG _manager_Obtain(struct LibraryManagerInterface *Self) {
    return ++Self->Data.RefCount;
}

static ULONG _manager_Release(struct LibraryManagerInterface *Self) {
    return --Self->Data.RefCount;
}

/* Manager interface vectors */
static CONST APTR lib_manager_vectors[] = {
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
static CONST struct TagItem lib_managerTags[] = {
    { MIT_Name,        (Tag)"__library"         },
    { MIT_VectorTable, (Tag)lib_manager_vectors },
    { MIT_Version,     1                        },
    { TAG_DONE,        0                        }
};

/* ------------------- Library Interface(s) ------------------------ */

Class *_DTClass_ObtainEngine(struct Interface *Self) {
	struct ClassBase *libBase = (struct ClassBase *)Self->Data.LibBase;
	return libBase->DTClass;
}

static CONST APTR main_vectors[] = {
    (APTR)_manager_Obtain,
    (APTR)_manager_Release,
    NULL,
    NULL,
    (APTR)_DTClass_ObtainEngine,
    (APTR)-1
};

/* Uncomment this line (and see below) if your library has a 68k jump table */
/* extern APTR VecTable68K[]; */

static CONST struct TagItem mainTags[] = {
    { MIT_Name,        (Tag)"main"       },
    { MIT_VectorTable, (Tag)main_vectors },
    { MIT_Version,     1                 },
    { TAG_DONE,        0                 }
};

static CONST CONST_APTR libInterfaces[] = {
    lib_managerTags,
    mainTags,
    NULL
};

static CONST struct TagItem libCreateTags[] = {
    { CLT_DataSize,    sizeof(struct ClassBase) },
    { CLT_InitFunc,    (Tag)libInit             },
    { CLT_Interfaces,  (Tag)libInterfaces       },
    /* Uncomment the following line if you have a 68k jump table */
    /* { CLT_Vector68K, (Tag)VecTable68K           }, */
    {TAG_DONE,         0                        }
};

/* ------------------- ROM Tag ------------------------ */
CONST struct Resident lib_res USED = {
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

