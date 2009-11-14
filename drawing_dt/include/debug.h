#ifndef DEBUG_H
#define DEBUG_H

#ifdef DEBUG
#define D(x) x
#define DB(x)   { DebugPrintF("%s\n",x); \
                }
#define bug DebugPrintF
#else
#define D(x)
#define DB(x)
#endif

#define ENTERING  D(bug("entering\n"))
#define LEAVING   D(bug("leaving\n"))

#endif /* DEBUG_H */
