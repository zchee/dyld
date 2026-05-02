/* Compatibility wrapper for private <vproc_priv.h>. */
#ifndef DYLD_COMPAT_VPROC_PRIV_H
#define DYLD_COMPAT_VPROC_PRIV_H

#if __has_include_next(<vproc_priv.h>)
  #include_next <vproc_priv.h>
#endif

#endif /* DYLD_COMPAT_VPROC_PRIV_H */
