/**
 * @file g729.c  G.729 audio codec module
 */
#include <stdlib.h>
#include <string.h>
#include <re.h>
#include <baresip.h>
#include <module.h>
#include <assert.h>

#include "bcg729/encoder.h"
#include "bcg729/decoder.h"

extern mem_alloc_cb mem_alloc_fn;
extern mem_deref_cb mem_deref_fn;
extern aucodec_register_cb aucodec_register_fn;
extern aucodec_unregister_cb aucodec_unregister_fn;

struct auenc_state {
	bcg729EncoderChannelContextStruct *enc;
};

static void auenc_state_destructor(void *arg) {
    struct auenc_state *s = arg;

    if (s->enc) {
		closeBcg729EncoderChannel(s->enc);
		s->enc = NULL;
    }
}

struct audec_state {
	bcg729DecoderChannelContextStruct *dec;
	unsigned int last_frames;	/* number of 10 ms frames in last received packet, used for PLC */
};

static void audec_state_destructor(void *arg) {
    struct audec_state *s = arg;

    if (s->dec) {
		closeBcg729DecoderChannel(s->dec);
		s->dec = NULL;
    }
}


static int encode_update(struct auenc_state **aesp,
                         const struct aucodec *ac,
                         struct auenc_param *prm, const char *fmtp) {
    struct auenc_state *st;
    int err = 0;
    (void)prm;
    (void)fmtp;

    if (!aesp || !ac)
        return EINVAL;

    if (*aesp)
        return 0;

    st = mem_alloc_fn(sizeof(*st), auenc_state_destructor);
    if (!st)
        return ENOMEM;
     
    st->enc = initBcg729EncoderChannel(0);
    if (!st->enc)
        err = ENOMEM;

//out:
    if (err)
        mem_deref_fn(st);
    else
        *aesp = st;

    return err;
}


static int decode_update(struct audec_state **adsp,
                         const struct aucodec *ac, const char *fmtp) {
    struct audec_state *st;
    int err = 0;
    (void)fmtp;

    if (!adsp || !ac)
        return EINVAL;

    if (*adsp)
        return 0;

    st = mem_alloc_fn(sizeof(*st), audec_state_destructor);
    if (!st)
        return ENOMEM;

    st->last_frames = 0;
    st->dec = initBcg729DecoderChannel();
    if (!st->dec)
        err = ENOMEM;

//out:
    if (err)
        mem_deref_fn(st);
    else
        *adsp = st;

    return err;
}

static int encode(struct auenc_state *st, uint8_t *buf, size_t *len,
                  const int16_t *sampv, size_t sampc) {
    size_t total_len = 0;
    if (!st || !buf || !len || !sampv)
        return EINVAL;
    assert(sampc % 80 == 0);
    /* each 80 samples (10 ms) encode to 10 bytes, *len is buffer capacity */
    if ((sampc / 80) * 10 > *len)
        return ENOMEM;
    while (sampc >= 80) {
        uint8_t frameSize = 0;
        bcg729Encoder(st->enc, sampv, buf, &frameSize);
        sampv += 80;
        sampc -= 80;
        buf += frameSize;
        total_len += frameSize;
    }
    *len = total_len;
    return 0;
}

static int decode(struct audec_state *st, int16_t *sampv, size_t *sampc,
                  const uint8_t *buf, size_t len) {
    size_t total_sampc = 0;
    if (!st || !sampv || !sampc || !buf)
        return EINVAL;
    /* Each 10-byte frame decodes to 80 samples; never write more than *sampc
       (output buffer capacity) samples, whatever the received payload size is
       (oversized RTP payload would overflow buffer otherwise).
       Trailing bytes that do not form full frame (e.g. 2-byte G.729 Annex B
       SID frame) are ignored. */
    while (len >= 10 && total_sampc + 80 <= *sampc) {
        bcg729Decoder(st->dec, buf, 10, 0, 0, 0, sampv);
        buf += 10;
        len -= 10;
        sampv += 80;
        total_sampc += 80;
    }
    if (total_sampc > 0)
        st->last_frames = total_sampc / 80;
    *sampc = total_sampc;

    return 0;
}

/* Packet loss concealment: called once when lost packet(s) are detected.
   Generates frames using bcg729 frame erasure concealment, as many as were in
   the last received packet (as opus module does), limited by *sampc capacity. */
static int plc(struct audec_state *st, int16_t *sampv, size_t *sampc) {
    size_t total_sampc = 0;
    unsigned int frames;
    if (!st || !sampv || !sampc)
        return EINVAL;
    frames = st->last_frames ? st->last_frames : 2;
    while (frames > 0 && total_sampc + 80 <= *sampc) {
        bcg729Decoder(st->dec, NULL, 0, 1, 0, 0, sampv);
        sampv += 80;
        total_sampc += 80;
        frames--;
    }
    *sampc = total_sampc;
    return 0;
}


static struct aucodec g729 = {
    LE_INIT, "18", "G729", 8000, 1, NULL,
    encode_update, encode,
    decode_update, decode, plc,
    NULL, NULL
};


static int module_init(void) {
    aucodec_register_fn(&g729);
    return 0;
}


static int module_close(void) {
    aucodec_unregister_fn(&g729);
    return 0;
}


/** Module exports */
EXPORT_SYM const struct mod_export DECL_EXPORTS(g729) = {
    "g729",
    "codec",
    module_init,
    module_close
};
