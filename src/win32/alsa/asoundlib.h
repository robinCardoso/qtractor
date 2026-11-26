#ifndef _WIN32_ALSA_ASOUNDLIB_H
#define _WIN32_ALSA_ASOUNDLIB_H

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif

#include <winsock2.h>
#include <synchapi.h>
int win32_alsa_poll(struct pollfd *pfds, unsigned long nfds, int timeout);
#define poll win32_alsa_poll

typedef struct _snd_seq snd_seq_t;
typedef uint8_t snd_seq_event_type_t;

typedef struct snd_seq_addr {
    unsigned char client;
    unsigned char port;
} snd_seq_addr_t;

typedef unsigned int snd_seq_tick_time_t;

typedef struct snd_seq_real_time {
    unsigned int tv_sec;
    unsigned int tv_nsec;
} snd_seq_real_time_t;

typedef union snd_seq_timestamp {
    snd_seq_tick_time_t tick;
    snd_seq_real_time_t time;
} snd_seq_timestamp_t;

typedef struct snd_seq_ev_note {
    unsigned char channel;
    unsigned char note;
    unsigned char velocity;
    unsigned char off_velocity;
    unsigned int duration;
} snd_seq_ev_note_t;

typedef struct snd_seq_ev_ctrl {
    unsigned char channel;
    unsigned char unused[3];
    unsigned int param;
    signed int value;
} snd_seq_ev_ctrl_t;

typedef struct snd_seq_ev_raw8 {
    unsigned char d[12];
} snd_seq_ev_raw8_t;

typedef struct snd_seq_ev_raw32 {
    unsigned int d[3];
} snd_seq_ev_raw32_t;

typedef struct snd_seq_ev_ext {
    unsigned int len;
    void *ptr;
} snd_seq_ev_ext_t;

typedef struct snd_seq_ev_queue_control {
    unsigned char queue;
    unsigned char unused[3];
    union {
        signed int value;
        snd_seq_timestamp_t time;
        unsigned int position;
        unsigned int d32[2];
        unsigned char d8[8];
    } param;
} snd_seq_ev_queue_control_t;

typedef struct snd_seq_event {
    snd_seq_event_type_t type;
    unsigned char flags;
    unsigned char tag;
    unsigned char queue;
    snd_seq_timestamp_t time;
    snd_seq_addr_t source;
    snd_seq_addr_t dest;
    union {
        snd_seq_ev_note_t note;
        snd_seq_ev_ctrl_t control;
        snd_seq_ev_raw8_t raw8;
        snd_seq_ev_raw32_t raw32;
        snd_seq_ev_ext_t ext;
        snd_seq_ev_queue_control_t queue;
        snd_seq_timestamp_t time;
        snd_seq_addr_t addr;
    } data;
} snd_seq_event_t;

enum snd_seq_event_type {
    SND_SEQ_EVENT_SYSTEM = 0,
    SND_SEQ_EVENT_RESULT = 1,
    SND_SEQ_EVENT_NOTE = 5,
    SND_SEQ_EVENT_NOTEON = 6,
    SND_SEQ_EVENT_NOTEOFF = 7,
    SND_SEQ_EVENT_KEYPRESS = 8,
    SND_SEQ_EVENT_CONTROLLER = 10,
    SND_SEQ_EVENT_PGMCHANGE = 11,
    SND_SEQ_EVENT_CHANPRESS = 12,
    SND_SEQ_EVENT_PITCHBEND = 13,
    SND_SEQ_EVENT_CONTROL14 = 14,
    SND_SEQ_EVENT_NONREGPARAM = 15,
    SND_SEQ_EVENT_REGPARAM = 16,
    SND_SEQ_EVENT_SONGPOS = 20,
    SND_SEQ_EVENT_SONGSEL = 21,
    SND_SEQ_EVENT_QFRAME = 22,
    SND_SEQ_EVENT_TIMESIGN = 23,
    SND_SEQ_EVENT_KEYSIGN = 24,
    SND_SEQ_EVENT_START = 30,
    SND_SEQ_EVENT_CONTINUE = 31,
    SND_SEQ_EVENT_STOP = 32,
    SND_SEQ_EVENT_SETPOS_TICK = 33,
    SND_SEQ_EVENT_SETPOS_TIME = 34,
    SND_SEQ_EVENT_TEMPO = 35,
    SND_SEQ_EVENT_CLOCK = 36,
    SND_SEQ_EVENT_TICK = 37,
    SND_SEQ_EVENT_QUEUE_SKEW = 38,
    SND_SEQ_EVENT_TUNE_REQUEST = 40,
    SND_SEQ_EVENT_RESET = 41,
    SND_SEQ_EVENT_SENSING = 42,
    SND_SEQ_EVENT_SYSEX = 130,
    SND_SEQ_EVENT_NONE = 255
};

#define SND_SEQ_OPEN_OUTPUT     1
#define SND_SEQ_OPEN_INPUT      2
#define SND_SEQ_OPEN_DUPLEX     (SND_SEQ_OPEN_OUTPUT|SND_SEQ_OPEN_INPUT)
#define SND_SEQ_NONBLOCK        0x0001

#define SND_SEQ_CLIENT_SYSTEM   0
#define SND_SEQ_PORT_SYSTEM_TIMER    0
#define SND_SEQ_PORT_SYSTEM_ANNOUNCE 1

#define SND_SEQ_PORT_CAP_READ       (1<<0)
#define SND_SEQ_PORT_CAP_WRITE      (1<<1)
#define SND_SEQ_PORT_CAP_SYNC_READ  (1<<2)
#define SND_SEQ_PORT_CAP_SYNC_WRITE (1<<3)
#define SND_SEQ_PORT_CAP_DUPLEX     (1<<4)
#define SND_SEQ_PORT_CAP_SUBS_READ  (1<<5)
#define SND_SEQ_PORT_CAP_SUBS_WRITE (1<<6)
#define SND_SEQ_PORT_CAP_NO_EXPORT  (1<<7)

#define SND_SEQ_PORT_TYPE_MIDI_GENERIC (1<<1)
#define SND_SEQ_PORT_TYPE_APPLICATION  (1<<20)

#define SND_SEQ_ADDRESS_UNKNOWN     253
#define SND_SEQ_ADDRESS_SUBSCRIBERS 254
#define SND_SEQ_ADDRESS_BROADCAST   255
#define SND_SEQ_QUEUE_DIRECT        253

#define SND_SEQ_TIME_STAMP_TICK     (0<<0)
#define SND_SEQ_TIME_STAMP_REAL     (1<<0)
#define SND_SEQ_TIME_MODE_ABS       (0<<1)
#define SND_SEQ_TIME_MODE_REL       (1<<1)

#define SND_SEQ_EVENT_LENGTH_FIXED    (0<<2)
#define SND_SEQ_EVENT_LENGTH_VARIABLE (1<<2)
#define SND_SEQ_EVENT_LENGTH_VARUSR   (2<<2)

#define SND_SEQ_REMOVE_INPUT        (1<<0)
#define SND_SEQ_REMOVE_OUTPUT       (1<<1)
#define SND_SEQ_REMOVE_DEST         (1<<2)
#define SND_SEQ_REMOVE_DEST_CHANNEL (1<<3)
#define SND_SEQ_REMOVE_TIME_BEFORE  (1<<4)
#define SND_SEQ_REMOVE_TIME_AFTER   (1<<5)
#define SND_SEQ_REMOVE_TIME_TICK    (1<<6)
#define SND_SEQ_REMOVE_EVENT_TYPE   (1<<7)
#define SND_SEQ_REMOVE_IGNORE_OFF   (1<<8)
#define SND_SEQ_REMOVE_TAG_MATCH    (1<<9)

#define SND_SEQ_TIMER_ALSA          0

typedef enum snd_seq_query_subs_type {
    SND_SEQ_QUERY_SUBS_READ = 0,
    SND_SEQ_QUERY_SUBS_WRITE = 1
} snd_seq_query_subs_type_t;

typedef struct snd_seq_client_info {
    int client;
    char name[64];
} snd_seq_client_info_t;

typedef struct snd_seq_port_info {
    snd_seq_addr_t addr;
    char name[64];
    unsigned int capability;
    unsigned int type;
    int timestamping;
    int timestamp_real;
    int timestamp_queue;
} snd_seq_port_info_t;

typedef struct snd_seq_port_subscribe {
    snd_seq_addr_t sender;
    snd_seq_addr_t dest;
} snd_seq_port_subscribe_t;

typedef struct snd_seq_query_subscribe {
    snd_seq_addr_t root;
    snd_seq_query_subs_type_t type;
    int index;
    snd_seq_addr_t addr;
} snd_seq_query_subscribe_t;

typedef struct snd_seq_queue_status {
    int queue;
    snd_seq_tick_time_t tick;
} snd_seq_queue_status_t;

typedef struct snd_seq_queue_tempo {
    int queue;
    unsigned int tempo;
    int ppq;
    unsigned int skew;
    unsigned int skew_base;
} snd_seq_queue_tempo_t;

typedef struct snd_seq_queue_timer {
    int queue;
    int type;
    int id;
} snd_seq_queue_timer_t;

typedef struct snd_seq_remove_events {
    unsigned int condition;
    int queue;
    snd_seq_timestamp_t time;
    unsigned char channel;
    unsigned char tag;
} snd_seq_remove_events_t;

#define snd_seq_client_info_alloca(ptr)     do { *(ptr) = (snd_seq_client_info_t*)alloca(sizeof(snd_seq_client_info_t)); memset(*(ptr), 0, sizeof(snd_seq_client_info_t)); } while (0)
#define snd_seq_port_info_alloca(ptr)       do { *(ptr) = (snd_seq_port_info_t*)alloca(sizeof(snd_seq_port_info_t)); memset(*(ptr), 0, sizeof(snd_seq_port_info_t)); } while (0)
#define snd_seq_port_subscribe_alloca(ptr)  do { *(ptr) = (snd_seq_port_subscribe_t*)alloca(sizeof(snd_seq_port_subscribe_t)); memset(*(ptr), 0, sizeof(snd_seq_port_subscribe_t)); } while (0)
#define snd_seq_query_subscribe_alloca(ptr) do { *(ptr) = (snd_seq_query_subscribe_t*)alloca(sizeof(snd_seq_query_subscribe_t)); memset(*(ptr), 0, sizeof(snd_seq_query_subscribe_t)); } while (0)
#define snd_seq_queue_status_alloca(ptr)    do { *(ptr) = (snd_seq_queue_status_t*)alloca(sizeof(snd_seq_queue_status_t)); memset(*(ptr), 0, sizeof(snd_seq_queue_status_t)); } while (0)
#define snd_seq_queue_tempo_alloca(ptr)     do { *(ptr) = (snd_seq_queue_tempo_t*)alloca(sizeof(snd_seq_queue_tempo_t)); memset(*(ptr), 0, sizeof(snd_seq_queue_tempo_t)); } while (0)
#define snd_seq_queue_timer_alloca(ptr)     do { *(ptr) = (snd_seq_queue_timer_t*)alloca(sizeof(snd_seq_queue_timer_t)); memset(*(ptr), 0, sizeof(snd_seq_queue_timer_t)); } while (0)
#define snd_seq_remove_events_alloca(ptr)   do { *(ptr) = (snd_seq_remove_events_t*)alloca(sizeof(snd_seq_remove_events_t)); memset(*(ptr), 0, sizeof(snd_seq_remove_events_t)); } while (0)

static inline void snd_seq_ev_clear(snd_seq_event_t *ev) { memset(ev, 0, sizeof(*ev)); }
static inline void snd_seq_ev_set_source(snd_seq_event_t *ev, unsigned char p) { ev->source.port = p; }
static inline void snd_seq_ev_set_dest(snd_seq_event_t *ev, unsigned char c, unsigned char p) { ev->dest.client = c; ev->dest.port = p; }
static inline void snd_seq_ev_set_subs(snd_seq_event_t *ev) { ev->dest.client = SND_SEQ_ADDRESS_SUBSCRIBERS; ev->dest.port = SND_SEQ_ADDRESS_UNKNOWN; }
static inline void snd_seq_ev_set_direct(snd_seq_event_t *ev) { ev->queue = SND_SEQ_QUEUE_DIRECT; }
static inline void snd_seq_ev_set_fixed(snd_seq_event_t *ev) { ev->flags &= ~0x0c; ev->flags |= SND_SEQ_EVENT_LENGTH_FIXED; }
static inline void snd_seq_ev_set_sysex(snd_seq_event_t *ev, unsigned int len, void *ptr) {
    ev->type = SND_SEQ_EVENT_SYSEX;
    ev->flags &= ~0x0c;
    ev->flags |= SND_SEQ_EVENT_LENGTH_VARIABLE;
    ev->data.ext.len = len;
    ev->data.ext.ptr = ptr;
}
static inline void snd_seq_ev_schedule_tick(snd_seq_event_t *ev, int q, int relative, unsigned int ttick) {
    ev->flags &= ~(0x03);
    ev->flags |= SND_SEQ_TIME_STAMP_TICK | (relative ? SND_SEQ_TIME_MODE_REL : SND_SEQ_TIME_MODE_ABS);
    ev->time.tick = ttick;
    ev->queue = (unsigned char)q;
}
static inline int snd_seq_ev_is_channel_type(const snd_seq_event_t *ev) {
    return (ev->type >= SND_SEQ_EVENT_NOTE && ev->type <= SND_SEQ_EVENT_REGPARAM);
}

static inline int snd_seq_client_info_get_client(const snd_seq_client_info_t *info) { return info->client; }
static inline void snd_seq_client_info_set_client(snd_seq_client_info_t *info, int client) { info->client = client; }
static inline const char *snd_seq_client_info_get_name(const snd_seq_client_info_t *info) { return info->name; }

static inline int snd_seq_port_info_get_port(const snd_seq_port_info_t *info) { return info->addr.port; }
static inline void snd_seq_port_info_set_client(snd_seq_port_info_t *info, int client) { info->addr.client = (unsigned char)client; }
static inline void snd_seq_port_info_set_port(snd_seq_port_info_t *info, int port) { info->addr.port = (unsigned char)port; }
static inline const char *snd_seq_port_info_get_name(const snd_seq_port_info_t *info) { return info->name; }
static inline unsigned int snd_seq_port_info_get_capability(const snd_seq_port_info_t *info) { return info->capability; }
static inline void snd_seq_port_info_set_timestamping(snd_seq_port_info_t *info, int enable) { info->timestamping = enable; }
static inline void snd_seq_port_info_set_timestamp_real(snd_seq_port_info_t *info, int enable) { info->timestamp_real = enable; }
static inline void snd_seq_port_info_set_timestamp_queue(snd_seq_port_info_t *info, int queue) { info->timestamp_queue = queue; }

static inline void snd_seq_port_subscribe_set_sender(snd_seq_port_subscribe_t *info, const snd_seq_addr_t *addr) { info->sender = *addr; }
static inline void snd_seq_port_subscribe_set_dest(snd_seq_port_subscribe_t *info, const snd_seq_addr_t *addr) { info->dest = *addr; }

static inline void snd_seq_query_subscribe_set_root(snd_seq_query_subscribe_t *info, const snd_seq_addr_t *addr) { info->root = *addr; }
static inline void snd_seq_query_subscribe_set_type(snd_seq_query_subscribe_t *info, snd_seq_query_subs_type_t type) { info->type = type; }
static inline void snd_seq_query_subscribe_set_index(snd_seq_query_subscribe_t *info, int index) { info->index = index; }
static inline int snd_seq_query_subscribe_get_index(const snd_seq_query_subscribe_t *info) { return info->index; }
static inline const snd_seq_addr_t *snd_seq_query_subscribe_get_addr(const snd_seq_query_subscribe_t *info) { return &info->addr; }

static inline unsigned int snd_seq_queue_status_get_tick_time(const snd_seq_queue_status_t *info) { return info->tick; }

static inline void snd_seq_queue_tempo_set_tempo(snd_seq_queue_tempo_t *info, unsigned int tempo) { info->tempo = tempo; }
static inline void snd_seq_queue_tempo_set_ppq(snd_seq_queue_tempo_t *info, int ppq) { info->ppq = ppq; }
static inline void snd_seq_queue_tempo_set_skew(snd_seq_queue_tempo_t *info, unsigned int skew) { info->skew = skew; }
static inline void snd_seq_queue_tempo_set_skew_base(snd_seq_queue_tempo_t *info, unsigned int base) { info->skew_base = base; }
static inline unsigned int snd_seq_queue_tempo_get_skew(const snd_seq_queue_tempo_t *info) { return info->skew; }
static inline unsigned int snd_seq_queue_tempo_get_skew_base(const snd_seq_queue_tempo_t *info) { return info->skew_base; }

typedef struct snd_timer_id { int dev_class; int sclass; int card; int device; int subdevice; } snd_timer_id_t;
typedef struct snd_timer_info { char name[64]; long resolution; int slave; } snd_timer_info_t;
typedef struct snd_timer_query snd_timer_query_t;
typedef struct snd_timer snd_timer_t;
#define SND_TIMER_OPEN_NONBLOCK 1
#define SND_TIMER_CLASS_NONE -1
#define SND_TIMER_CLASS_GLOBAL 1
#define snd_timer_id_alloca(ptr)   do { *(ptr) = (snd_timer_id_t*)alloca(sizeof(snd_timer_id_t)); memset(*(ptr), 0, sizeof(snd_timer_id_t)); } while (0)
#define snd_timer_info_alloca(ptr) do { *(ptr) = (snd_timer_info_t*)alloca(sizeof(snd_timer_info_t)); memset(*(ptr), 0, sizeof(snd_timer_info_t)); } while (0)
static inline void snd_timer_id_set_class(snd_timer_id_t *id, int c) { id->dev_class = c; }
static inline void snd_timer_id_set_card(snd_timer_id_t *id, int c) { id->card = c; }
static inline void snd_timer_id_set_device(snd_timer_id_t *id, int d) { id->device = d; }
static inline void snd_timer_id_set_subdevice(snd_timer_id_t *id, int s) { id->subdevice = s; }
static inline int snd_timer_id_get_class(const snd_timer_id_t *id) { return id->dev_class; }
static inline int snd_timer_id_get_sclass(const snd_timer_id_t *id) { return id->sclass; }
static inline int snd_timer_id_get_card(const snd_timer_id_t *id) { return id->card; }
static inline int snd_timer_id_get_device(const snd_timer_id_t *id) { return id->device; }
static inline int snd_timer_id_get_subdevice(const snd_timer_id_t *id) { return id->subdevice; }
static inline const char *snd_timer_info_get_name(const snd_timer_info_t *info) { return info->name; }
static inline long snd_timer_info_get_resolution(const snd_timer_info_t *info) { return info->resolution; }
static inline int snd_timer_info_is_slave(const snd_timer_info_t *info) { return info->slave; }
static inline int snd_timer_query_open(snd_timer_query_t **, const char *, int) { return -1; }
static inline int snd_timer_query_close(snd_timer_query_t *) { return 0; }
static inline int snd_timer_query_next_device(snd_timer_query_t *, snd_timer_id_t *) { return -1; }
static inline int snd_timer_query_info(snd_timer_query_t *, snd_timer_info_t *) { return -1; }
static inline int snd_timer_open(snd_timer_t **, const char *, int) { return -1; }
static inline int snd_timer_close(snd_timer_t *) { return 0; }
static inline int snd_timer_info(snd_timer_t *, snd_timer_info_t *) { return -1; }

static inline void snd_seq_queue_timer_set_type(snd_seq_queue_timer_t *info, int type) { info->type = type; }
static inline void snd_seq_queue_timer_set_id(snd_seq_queue_timer_t *info, const snd_timer_id_t *) { info->id = 0; }

static inline void snd_seq_remove_events_set_condition(snd_seq_remove_events_t *info, unsigned int cond) { info->condition = cond; }
static inline void snd_seq_remove_events_set_queue(snd_seq_remove_events_t *info, int queue) { info->queue = queue; }
static inline void snd_seq_remove_events_set_time(snd_seq_remove_events_t *info, const snd_seq_timestamp_t *time) { info->time = *time; }
static inline void snd_seq_remove_events_set_channel(snd_seq_remove_events_t *info, unsigned char channel) { info->channel = channel; }
static inline void snd_seq_remove_events_set_tag(snd_seq_remove_events_t *info, unsigned char tag) { info->tag = tag; }

int snd_seq_open(snd_seq_t **handle, const char *name, int streams, int mode);
int snd_seq_close(snd_seq_t *handle);
int snd_seq_client_id(snd_seq_t *handle);
int snd_seq_set_client_name(snd_seq_t *handle, const char *name);
int snd_seq_create_simple_port(snd_seq_t *seq, const char *name, unsigned int caps, unsigned int type);
int snd_seq_delete_simple_port(snd_seq_t *seq, int port);
int snd_seq_get_any_client_info(snd_seq_t *seq, int client, snd_seq_client_info_t *info);
int snd_seq_query_next_client(snd_seq_t *seq, snd_seq_client_info_t *info);
int snd_seq_get_port_info(snd_seq_t *seq, int port, snd_seq_port_info_t *info);
int snd_seq_set_port_info(snd_seq_t *seq, int port, snd_seq_port_info_t *info);
int snd_seq_get_any_port_info(snd_seq_t *seq, int client, int port, snd_seq_port_info_t *info);
int snd_seq_query_next_port(snd_seq_t *seq, snd_seq_port_info_t *info);
int snd_seq_subscribe_port(snd_seq_t *seq, snd_seq_port_subscribe_t *sub);
int snd_seq_unsubscribe_port(snd_seq_t *seq, snd_seq_port_subscribe_t *sub);
int snd_seq_query_port_subscribers(snd_seq_t *seq, snd_seq_query_subscribe_t *subs);
int snd_seq_alloc_queue(snd_seq_t *seq);
int snd_seq_free_queue(snd_seq_t *seq, int q);
int snd_seq_start_queue(snd_seq_t *seq, int q, snd_seq_event_t *ev);
int snd_seq_stop_queue(snd_seq_t *seq, int q, snd_seq_event_t *ev);
int snd_seq_get_queue_status(snd_seq_t *seq, int q, snd_seq_queue_status_t *status);
int snd_seq_get_queue_tempo(snd_seq_t *seq, int q, snd_seq_queue_tempo_t *tempo);
int snd_seq_set_queue_tempo(snd_seq_t *seq, int q, snd_seq_queue_tempo_t *tempo);
int snd_seq_set_queue_timer(snd_seq_t *seq, int q, snd_seq_queue_timer_t *timer);
int snd_seq_event_input(snd_seq_t *seq, snd_seq_event_t **ev);
int snd_seq_event_input_pending(snd_seq_t *seq, int fetch_sequencer);
int snd_seq_free_event(snd_seq_event_t *ev);
int snd_seq_event_output(snd_seq_t *seq, snd_seq_event_t *ev);
int snd_seq_event_output_direct(snd_seq_t *seq, snd_seq_event_t *ev);
int snd_seq_drain_output(snd_seq_t *seq);
int snd_seq_drop_input(snd_seq_t *seq);
int snd_seq_drop_output(snd_seq_t *seq);
int snd_seq_remove_events(snd_seq_t *seq, snd_seq_remove_events_t *info);
int snd_seq_poll_descriptors_count(snd_seq_t *handle, short events);
int snd_seq_poll_descriptors(snd_seq_t *handle, struct pollfd *pfds, unsigned int space, short events);

typedef struct snd_midi_event snd_midi_event_t;
int snd_midi_event_new(size_t bufsize, snd_midi_event_t **rdev);
void snd_midi_event_free(snd_midi_event_t *dev);
void snd_midi_event_init(snd_midi_event_t *dev);
void snd_midi_event_reset_encode(snd_midi_event_t *dev);
void snd_midi_event_reset_decode(snd_midi_event_t *dev);
void snd_midi_event_no_status(snd_midi_event_t *dev, int on);
long snd_midi_event_encode(snd_midi_event_t *dev, const unsigned char *buf, long count, snd_seq_event_t *ev);
long snd_midi_event_decode(snd_midi_event_t *dev, unsigned char *buf, long count, const snd_seq_event_t *ev);

#ifdef __cplusplus
}
#endif

#endif
