/*
** File:        svg_desc.c
** Description: svg.datatype descriptor
**
** OpenAmiga.org
**  This file is part of the OpenAmiga "2D structured art datatype superclass"
**
** For more information look at:
**   http://openamiga.org/?function=viewproject&projectid=51
**
*/

#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/datatypes.h>

/* we don't have our class library base yet, therefore we use the resources from the given DTHookContext */
#undef SysBase
#undef DOSBase
#undef UtilityBase
#define SysBase     (dthc -> dthc_SysBase)
#define UtilityBase (dthc -> dthc_UtilityBase)
#define DOSBase     (dthc -> dthc_DOSBase)

#undef IExec
#undef IDOS
#undef IUtility
#define IExec     (dthc -> dthc_IExec)
#define IUtility (dthc -> dthc_IUtility)
#define IDOS     (dthc -> dthc_IDOS)

BOOL _start( struct DTHookContext *dthc )  // DTHook
{
	struct FileInfoBlock *fib = dthc->dthc_FIB;
	long size=0;
	char match[14];

	/* Ideally we need to search for <!DOCTYPE svg
	** This code just does a filename compare instead.
	*/

	IDOS->ParsePatternNoCase("#?.svg", &match, 14);
	if(IDOS->MatchPatternNoCase(&match, fib->fib_FileName)) {
		return(TRUE);
	}

    return(FALSE);
}
