/*
 * SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <linux/bpf.h> /* __sk_buff */
#include <linux/if_ether.h> /* ETH_P_IP */
#include <linux/pkt_cls.h> /* TC_ACT_SHOT, TC_ACT_UNSPEC */
#include <bpf/bpf_endian.h> /* bpf_htons */
#include <bpf/bpf_helpers.h> /* SEC */

SEC("tcx/ingress")

int v4nish(const struct __sk_buff * skb)
{
    if (skb->protocol == bpf_htons(ETH_P_IP))
    {
        return TCX_DROP;
    }

    return TCX_NEXT;
}

const char LICENSE[] SEC("license") = "GPL-3.0-or-later";
