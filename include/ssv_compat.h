#ifndef _SSV_COMPAT_H_
#define _SSV_COMPAT_H_

#include <linux/version.h>
#include <linux/timer.h>
#include <linux/string.h>
#include <linux/sched.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 11, 0)
#include <linux/sched/clock.h>
#endif
#include <net/mac80211.h>

/* Interface association state moved from bss_conf to vif->cfg in 6.0 */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 0, 0)
#define SSV_VIF_ASSOC(v)	((v)->cfg.assoc)
#define SSV_VIF_AID(v)		((v)->cfg.aid)
#else
#define SSV_VIF_ASSOC(v)	((v)->bss_conf.assoc)
#define SSV_VIF_AID(v)		((v)->bss_conf.aid)
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 0, 0)
#define SSV_VIF_CHANCTX(v)	rcu_access_pointer((v)->bss_conf.chanctx_conf)
#else
#define SSV_VIF_CHANCTX(v)	((v)->chanctx_conf)
#endif

/* ieee80211_sta capabilities live in the deflink since 5.19 */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 19, 0)
#define SSV_STA_HT_CAP(s)	((s)->deflink.ht_cap)
#else
#define SSV_STA_HT_CAP(s)	((s)->ht_cap)
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 16, 0)
#define ssv_timer_container_of(var, t, field)	timer_container_of(var, t, field)
#else
#define ssv_timer_container_of(var, t, field)	from_timer(var, t, field)
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 2, 0)
#define ssv_timer_delete_sync(t)	timer_delete_sync(t)
#else
#define ssv_timer_delete_sync(t)	del_timer_sync(t)
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 8, 0)
#define ssv_cpu_clock()		local_clock()
#else
#define ssv_cpu_clock()		cpu_clock(UINT_MAX)
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 0, 0)
#define ssv_ieee80211_tx_status(hw, skb)	ieee80211_tx_status_skb(hw, skb)
#else
#define ssv_ieee80211_tx_status(hw, skb)	ieee80211_tx_status(hw, skb)
#endif

/* strncpy() is gone from the kernel; the driver copies chip ids of exactly
 * n characters without a terminator, which strscpy() would cut short. */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(7, 0, 0)
static inline char *ssv_strncpy(char *d, const char *s, size_t n)
{
	size_t l = strnlen(s, n);

	memcpy(d, s, l);
	memset(d + l, 0, n - l);
	return d;
}
#define strncpy(d, s, n)	ssv_strncpy(d, s, n)
#endif

/* no framebuffer on a headless kernel: the Android screen-blank notifier has nothing to hook */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 0, 0) && !IS_ENABLED(CONFIG_FB)
#define SSV_NO_FB
#endif

#endif /* _SSV_COMPAT_H_ */
