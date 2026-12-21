// SPDX-License-Identifier: AGPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 grommunio GmbH
// This file is part of Gromox.
#pragma once
#include <cstdint>
#include <ctime>
#include <optional>

namespace gromox::wsbase {

/**
 * Out-of-office settings of a mailbox, as autoreply_getprop gives them,
 * and what is known of the sender asking about it.
 *
 * @state:        PR_EC_OUTOFOFFICE: 0 off, 1 on, 2 (or more) on between
 *                @from and @until, like autoreply_make_oofstate reads it
 * @from/@until:  PR_EC_OUTOFOFFICE_FROM/UNTIL in Unix time
 * @same_org:     the sender is in the organization of the mailbox
 * @allow_external: PR_EC_ALLOW_EXTERNAL
 * @known_only:   PR_EC_EXTERNAL_AUDIENCE: external replies go to contacts only
 * @sender_known: the sender is among the contacts of the mailbox
 */
struct oof_settings {
	uint32_t state = 0;
	std::optional<time_t> from, until;
	bool same_org = true, allow_external = false, known_only = false;
	bool sender_known = false;
};

enum class oof_tip_state : uint8_t { disabled, enabled, scheduled };

struct oof_tip {
	oof_tip_state state = oof_tip_state::disabled;
	/* The reply is the external one, else the internal one */
	bool external = false;
};

/**
 * The out-of-office mail tip of a mailbox for a sender at @now: the reply
 * that delivery would send them (mda/exmdb_local/auto_response.cpp), if any.
 */
inline oof_tip oof_mail_tip(const oof_settings &s, time_t now)
{
	oof_tip t;
	if (s.state == 1)
		t.state = oof_tip_state::enabled;
	else if (s.state >= 2 && s.from && s.until && *s.from <= now && now < *s.until)
		t.state = oof_tip_state::scheduled;
	else
		return t;
	if (s.same_org)
		return t;
	if (!s.allow_external || (s.known_only && !s.sender_known))
		return {};
	t.external = true;
	return t;
}

}
