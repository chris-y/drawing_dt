/* dispatch.c */
Class *initClass (struct ClassBase *libBase);
BOOL readPrefs (struct ClassBase *libBase, struct BinaryData *bd, STRPTR file);
void useDefaultFont (struct ClassBase *libBase, struct BinaryData *bd);
ULONG dispatch (Class *cl, Object *obj, Msg msg);
ULONG getattr (Class *cl, Object *obj, struct opGet *msg);
ULONG setattrs (Class *cl, Object *obj, struct opSet *msg);
ULONG layout (struct ClassBase *libBase, Class *cl, Object *obj, struct gpLayout *gpl);
ULONG render(struct ClassBase *libBase, Class *cl, Object *obj, struct gpRender *gpr);
LONG formatline (struct ClassBase *libBase, struct BinaryData *bd, STRPTR *start, STRPTR buf, ULONG num);
ULONG getstring (Class *cl, Object *obj, struct dtbGetString *msg);
UBYTE *searchstring (UBYTE *buf, LONG len, STRPTR string, LONG slen, LONG direction);

/* subs.c */
VARARGS68K ULONG notifyAttrChanges (Class *cl, Object *obj, void *ginfo, ULONG flags, ...);
VARARGS68K ULONG setSuperAttrs (Class *cl, Object *obj, void *ginfo, ...);
VARARGS68K ULONG setAttrs (Class *cl, Object *obj, void *ginfo, ...);
VARARGS68K ULONG updateAttrs (Class *cl, Object *obj, void *ginfo, ...);
VARARGS68K ULONG DoAsyncMethod (Class *cl, Object *obj, Msg msg, ...);
ULONG DoAsyncMethodA (Class *cl, Object *obj, Msg msg, struct TagItem *tagList);
ULONG asyncmethodfunc (STRPTR argstr, int32 arglen, struct ExecBase *SysBase);
