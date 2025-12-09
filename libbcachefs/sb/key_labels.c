// SPDX-License-Identifier: GPL-2.0

#include "bcachefs.h"
#include "sb/key_labels.h"
#include "sb/io.h"

static int bch2_sb_key_labels_validate(struct bch_sb *sb, struct bch_sb_field *f,
				       enum bch_validate_flags flags, struct printbuf *err)
{
	struct bch_sb_field_key_labels *kl = field_to_type(f, key_labels);
	unsigned i;

	for (i = 0; i < le64_to_cpu(kl->nr_labels); i++) {
		// Validation logic if needed. 
		// For now just ensure strings are null terminated or valid chars if we care.
		// The labels are char[BCH_KEY_LABEL_MAX] which is fixed size.
	}

	return 0;
}

static void bch2_sb_key_labels_to_text(struct printbuf *out,
				       struct bch_fs *c,
				       struct bch_sb *sb,
				       struct bch_sb_field *f)
{
	struct bch_sb_field_key_labels *kl = field_to_type(f, key_labels);
	unsigned i;

	for (i = 0; i < le64_to_cpu(kl->nr_labels); i++) {
		if (kl->labels[i].label[0]) {
			prt_printf(out, "Key %u: %s\n", i, kl->labels[i].label);
		}
	}
}

const struct bch_sb_field_ops bch_sb_field_ops_key_labels = {
	.validate	= bch2_sb_key_labels_validate,
	.to_text	= bch2_sb_key_labels_to_text,
};
