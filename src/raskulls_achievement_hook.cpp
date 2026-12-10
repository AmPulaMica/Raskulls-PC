// Raskulls-PC v0.1.2: Avoid an achievement enumeration path that corrupts guest memory
// when the Reinforcements add-ons are installed.
// This replaces only the XamEnumerate wrapper call from sub_82495990.
// All other calls to sub_8217E238 still use the original generated function.

#include "generated/skull_init.h"
#include <rex/ppc/hook.h>

REX_EXTERN(__imp__sub_8217E238);

REX_HOOK_RAW(sub_8217E238) {
    // sub_82495990 calls the enumerator with this return address.
    // Return a nonzero status, matching the successful tested workaround.
    if (ctx.lr == 0x824959F4) {
        ctx.r3.u32 = 1;
        return;
    }

    // Preserve normal behavior for every other caller.
    __imp__sub_8217E238(ctx, base);
}
