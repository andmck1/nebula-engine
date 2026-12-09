#pragma once

#define NS_NEBULA_BEGIN                                                        \
    namespace nebula                                                           \
    {
#define NS_NEBULA_END }

#define NS_NEBULA_CORE_BEGIN                                                   \
    NS_NEBULA_BEGIN namespace core                                             \
    {
#define NS_NEBULA_CORE_END                                                     \
    }                                                                          \
    NS_NEBULA_END
