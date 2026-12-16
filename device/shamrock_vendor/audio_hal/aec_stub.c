#include <stddef.h>
#include "audio_aec.h"
int init_aec(int r, int n, int m, struct aec_t **a) { (void)r; (void)n; (void)m; *a = NULL; return 0; }
void release_aec(struct aec_t *a) { (void)a; }
int init_aec_reference_config(struct aec_t *a, struct alsa_stream_out *o) { (void)a; (void)o; return 0; }
void destroy_aec_reference_config(struct aec_t *a) { (void)a; }
int init_aec_mic_config(struct aec_t *a, struct alsa_stream_in *i) { (void)a; (void)i; return 0; }
void destroy_aec_mic_config(struct aec_t *a) { (void)a; }
void aec_set_spk_running(struct aec_t *a, bool s) { (void)a; (void)s; }
bool aec_get_spk_running(struct aec_t *a) { (void)a; return false; }
int write_to_reference_fifo(struct aec_t *a, void *b, struct aec_info *i) { (void)a; (void)b; (void)i; return 0; }
int get_reference_samples(struct aec_t *a, void *b, struct aec_info *i) { (void)a; (void)b; (void)i; return -1; }
