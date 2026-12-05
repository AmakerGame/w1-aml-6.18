/* SPDX-License-Identifier: GPL-2.0 */
/*
 * X96 Max Plus Ultra: keep the W1 driver off the text console.
 *
 * printk() writes to the console when the message level is below the console
 * loglevel (7 in this image).  pr_err() (3), pr_warn() (4) and pr_info() (6)
 * therefore overwrite whatever the user has on screen -- the driver used to
 * print its error paths and its load banner over the Armbian console text.
 *
 * Every diagnostic in this driver is emitted at KERN_DEBUG (7) instead: it
 * never reaches the console and dmesg only records it when the console
 * loglevel is raised above 7.  The kernel is built with CONFIG_DYNAMIC_DEBUG,
 * so the messages stay in the module and can be switched on per module when
 * they are actually needed:
 *
 *   echo 'module vlsicomm +p' > /sys/kernel/debug/dynamic_debug/control
 *   echo 'module aml_sdio +p' > /sys/kernel/debug/dynamic_debug/control
 */
#ifndef W1_LOGS_H
#define W1_LOGS_H

#include <linux/printk.h>

#undef pr_emerg
#undef pr_alert
#undef pr_crit
#undef pr_err
#undef pr_warn
#undef pr_notice
#undef pr_info

#define pr_emerg(...)   pr_debug(__VA_ARGS__)
#define pr_alert(...)   pr_debug(__VA_ARGS__)
#define pr_crit(...)    pr_debug(__VA_ARGS__)
#define pr_err(...)     pr_debug(__VA_ARGS__)
#define pr_warn(...)    pr_debug(__VA_ARGS__)
#define pr_notice(...)  pr_debug(__VA_ARGS__)
#define pr_info(...)    pr_debug(__VA_ARGS__)

#endif /* W1_LOGS_H */
