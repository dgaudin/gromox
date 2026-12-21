// SPDX-License-Identifier: AGPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 grommunio GmbH
// This file is part of Gromox.
#include <cstdio>
#include <cstdlib>
#include "../exch/wsbase/oof.hpp"

using namespace gromox::wsbase;
using S = oof_tip_state;

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__, #x); return EXIT_FAILURE; } } while (false)

static constexpr time_t now = 1798700000, hour = 3600;

static int t_state()
{
	oof_settings s;
	CHECK(oof_mail_tip(s, now).state == S::disabled);
	s.state = 1;
	CHECK(oof_mail_tip(s, now).state == S::enabled);
	/* An enabled state does not depend on the window */
	s.from  = now + hour;
	s.until = now + 2 * hour;
	CHECK(oof_mail_tip(s, now).state == S::enabled);
	s.state = 2;
	CHECK(oof_mail_tip(s, now).state == S::disabled);
	s.from = now;
	CHECK(oof_mail_tip(s, now).state == S::scheduled);
	s.from  = now - 2 * hour;
	s.until = now;
	CHECK(oof_mail_tip(s, now).state == S::disabled);
	s.until.reset();
	CHECK(oof_mail_tip(s, now).state == S::disabled);
	/* Delivery reads any state above 1 as scheduled */
	s.state = 3;
	CHECK(oof_mail_tip(s, now).state == S::disabled);
	s.until = now + hour;
	CHECK(oof_mail_tip(s, now).state == S::scheduled);
	return EXIT_SUCCESS;
}

static int t_audience()
{
	oof_settings s;
	s.state = 1;
	auto t = oof_mail_tip(s, now);
	CHECK(t.state == S::enabled && !t.external);
	s.same_org = false;
	CHECK(oof_mail_tip(s, now).state == S::disabled);
	s.allow_external = true;
	t = oof_mail_tip(s, now);
	CHECK(t.state == S::enabled && t.external);
	s.known_only = true;
	CHECK(oof_mail_tip(s, now).state == S::disabled);
	s.sender_known = true;
	t = oof_mail_tip(s, now);
	CHECK(t.state == S::enabled && t.external);
	/* Nothing to tell when the reply is off */
	s.state = 0;
	t = oof_mail_tip(s, now);
	CHECK(t.state == S::disabled && !t.external);
	return EXIT_SUCCESS;
}

int main()
{
	if (t_state() != EXIT_SUCCESS || t_audience() != EXIT_SUCCESS)
		return EXIT_FAILURE;
	return EXIT_SUCCESS;
}
