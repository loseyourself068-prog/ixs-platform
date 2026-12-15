#ifndef IZS64_USB4_H
#define IZS64_USB4_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* USB-C and High-Speed Interconnect. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_usb4_topology_query(izs_data_buffer* out_topology);
izs_status_t izs_usb4_port_capabilities(uint64_t port, izs_data_buffer* out_caps);
izs_status_t izs_usb4_alt_mode_enumerate(uint64_t port, izs_data_buffer* out_modes);
izs_status_t izs_usb4_alt_mode_enter(uint64_t port, uint32_t mode);
izs_status_t izs_usb4_alt_mode_exit(uint64_t port);
izs_status_t izs_usb4_power_contract_query(uint64_t port, izs_data_buffer* out_contract);
izs_status_t izs_usb4_power_contract_request(uint64_t port, uint32_t millivolts, uint32_t milliamps);
izs_status_t izs_usb4_tunnel_create(uint64_t port, uint32_t protocol, uint64_t* out_tunnel);
izs_status_t izs_usb4_tunnel_destroy(uint64_t tunnel);
izs_status_t izs_usb4_link_status(uint64_t port, uint32_t* out_status);
izs_status_t izs_usb4_cable_identity_query(uint64_t port, izs_data_buffer* out_identity);
izs_status_t izs_usb4_port_event_subscribe(uint64_t port, uint64_t* out_subscription);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_USB4_H */
