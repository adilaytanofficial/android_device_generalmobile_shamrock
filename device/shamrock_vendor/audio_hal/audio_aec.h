/* shamrock: the db845c HAL's AEC reference plumbing is not built (AEC_HAL was
 * off there too). These no-op stand-ins keep audio_hw.c unchanged otherwise;
 * an ECHO_REFERENCE input reads silence. */
#ifndef _AUDIO_AEC_H_
#define _AUDIO_AEC_H_
#include <stdbool.h>
#include "audio_hw.h"
struct aec_t;
int init_aec(int sampling_rate, int num_reference_channels, int num_microphone_channels, struct aec_t **);
void release_aec(struct aec_t *aec);
int init_aec_reference_config(struct aec_t *aec, struct alsa_stream_out *out);
void destroy_aec_reference_config(struct aec_t *aec);
int init_aec_mic_config(struct aec_t *aec, struct alsa_stream_in *in);
void destroy_aec_mic_config(struct aec_t *aec);
void aec_set_spk_running(struct aec_t *aec, bool state);
bool aec_get_spk_running(struct aec_t *aec);
int write_to_reference_fifo(struct aec_t *aec, void *buffer, struct aec_info *info);
int get_reference_samples(struct aec_t *aec, void *buffer, struct aec_info *info);
#define process_aec(...) ((int)0)
#endif
