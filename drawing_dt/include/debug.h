#ifndef DEBUG_H
#define DEBUG_H

#ifdef DEBUG
#define D(x) x
#define DB(x)   { bug(__FILE__ "(%4ld):" __FUNC__ "() :",__LINE__); \
                  bug x; \
                }
#define bug DebugPrintF
#else
#define D(x)
#define DB(x)
#endif

#define ENTERING  D(bug("entering " __FUNC__ "()\n"))
#define LEAVING   D(bug("leaving " __FUNC__ "()\n"))

#endif /* DEBUG_H */
