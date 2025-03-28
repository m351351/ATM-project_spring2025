#ifndef DLL_MERI_GLOBAL_H
#define DLL_MERI_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(DLL_MERI_LIBRARY)
#define DLL_MERI_EXPORT Q_DECL_EXPORT
#else
#define DLL_MERI_EXPORT Q_DECL_IMPORT
#endif

#endif // DLL_MERI_GLOBAL_H
