#include "alsa/asoundlib.h"
#include <windows.h>
#include <mmsystem.h>
#include <vector>
#include <deque>
#include <mutex>
#include <string>

struct _snd_seq {
    int client_id = 128;
    std::string client_name = "Qtractor";
    std::mutex mtx;
    std::deque<snd_seq_event_t> in_queue;
    std::vector<HMIDIIN> midi_ins;
    std::vector<HMIDIOUT> midi_outs;
    struct PortInfo {
        int id;
        std::string name;
        unsigned int caps;
        unsigned int type;
    };
    std::vector<PortInfo> ports;
    int next_port_id = 0;
    unsigned int tempo = 500000;
    int ppq = 960;
    unsigned int skew = 0x10000;
    unsigned int skew_base = 0x10000;
    DWORD start_tick = 0;
};

static void CALLBACK win32_midi_in_proc(HMIDIIN, UINT wMsg, DWORD_PTR dwInstance, DWORD_PTR dwParam1, DWORD_PTR)
{
    if (wMsg != MIM_DATA)
        return;
    _snd_seq *seq = reinterpret_cast<_snd_seq *>(dwInstance);
    if (!seq)
        return;

    DWORD msg = static_cast<DWORD>(dwParam1);
    unsigned char status = msg & 0xFF;
    unsigned char data1 = (msg >> 8) & 0x7F;
    unsigned char data2 = (msg >> 16) & 0x7F;
    unsigned char cmd = status & 0xF0;
    unsigned char ch = status & 0x0F;

    snd_seq_event_t ev;
    snd_seq_ev_clear(&ev);
    ev.source.client = 1;
    ev.source.port = 0;

    switch (cmd) {
    case 0x80:
        ev.type = SND_SEQ_EVENT_NOTEOFF;
        ev.data.note.channel = ch;
        ev.data.note.note = data1;
        ev.data.note.velocity = data2;
        break;
    case 0x90:
        ev.type = (data2 == 0) ? SND_SEQ_EVENT_NOTEOFF : SND_SEQ_EVENT_NOTEON;
        ev.data.note.channel = ch;
        ev.data.note.note = data1;
        ev.data.note.velocity = data2;
        break;
    case 0xA0:
        ev.type = SND_SEQ_EVENT_KEYPRESS;
        ev.data.note.channel = ch;
        ev.data.note.note = data1;
        ev.data.note.velocity = data2;
        break;
    case 0xB0:
        ev.type = SND_SEQ_EVENT_CONTROLLER;
        ev.data.control.channel = ch;
        ev.data.control.param = data1;
        ev.data.control.value = data2;
        break;
    case 0xC0:
        ev.type = SND_SEQ_EVENT_PGMCHANGE;
        ev.data.control.channel = ch;
        ev.data.control.value = data1;
        break;
    case 0xD0:
        ev.type = SND_SEQ_EVENT_CHANPRESS;
        ev.data.control.channel = ch;
        ev.data.control.value = data1;
        break;
    case 0xE0:
        ev.type = SND_SEQ_EVENT_PITCHBEND;
        ev.data.control.channel = ch;
        ev.data.control.value = ((data2 << 7) | data1) - 8192;
        break;
    default:
        return;
    }

    std::lock_guard<std::mutex> lock(seq->mtx);
    seq->in_queue.push_back(ev);
}

static _snd_seq *g_last_seq = nullptr;

int snd_seq_open(snd_seq_t **handle, const char *, int, int)
{
    auto *seq = new _snd_seq();
    seq->start_tick = GetTickCount();
    g_last_seq = seq;
    *handle = seq;
    return 0;
}

int snd_seq_close(snd_seq_t *handle)
{
    if (!handle) return 0;
    for (HMIDIIN h : handle->midi_ins) {
        midiInStop(h);
        midiInClose(h);
    }
    for (HMIDIOUT h : handle->midi_outs) {
        midiOutClose(h);
    }
    delete handle;
    return 0;
}

int snd_seq_client_id(snd_seq_t *handle) { return handle ? handle->client_id : -1; }

int snd_seq_set_client_name(snd_seq_t *handle, const char *name)
{
    if (handle && name) handle->client_name = name;
    return 0;
}

int snd_seq_create_simple_port(snd_seq_t *seq, const char *name, unsigned int caps, unsigned int type)
{
    if (!seq) return -1;
    std::lock_guard<std::mutex> lock(seq->mtx);
    int id = seq->next_port_id++;
    seq->ports.push_back({id, name ? name : "", caps, type});
    return id;
}

int snd_seq_delete_simple_port(snd_seq_t *seq, int port)
{
    if (!seq) return -1;
    std::lock_guard<std::mutex> lock(seq->mtx);
    for (auto it = seq->ports.begin(); it != seq->ports.end(); ++it) {
        if (it->id == port) {
            seq->ports.erase(it);
            return 0;
        }
    }
    return -1;
}

int snd_seq_get_any_client_info(snd_seq_t *seq, int client, snd_seq_client_info_t *info)
{
    if (!info) return -1;
    info->client = client;
    if (client == 1) {
        strncpy(info->name, "Windows MIDI In", sizeof(info->name) - 1);
        return 0;
    } else if (client == 2) {
        strncpy(info->name, "Windows MIDI Out", sizeof(info->name) - 1);
        return 0;
    } else if (seq && client == seq->client_id) {
        strncpy(info->name, seq->client_name.c_str(), sizeof(info->name) - 1);
        return 0;
    }
    return -1;
}

int snd_seq_query_next_client(snd_seq_t *seq, snd_seq_client_info_t *info)
{
    if (!info) return -1;
    if (info->client < 1) {
        info->client = 1;
        strncpy(info->name, "Windows MIDI In", sizeof(info->name) - 1);
        return 0;
    } else if (info->client < 2) {
        info->client = 2;
        strncpy(info->name, "Windows MIDI Out", sizeof(info->name) - 1);
        return 0;
    } else if (seq && info->client < seq->client_id) {
        info->client = seq->client_id;
        strncpy(info->name, seq->client_name.c_str(), sizeof(info->name) - 1);
        return 0;
    }
    return -1;
}

int snd_seq_get_port_info(snd_seq_t *seq, int port, snd_seq_port_info_t *info)
{
    return snd_seq_get_any_port_info(seq, seq ? seq->client_id : 128, port, info);
}

int snd_seq_set_port_info(snd_seq_t *, int, snd_seq_port_info_t *) { return 0; }

int snd_seq_get_any_port_info(snd_seq_t *seq, int client, int port, snd_seq_port_info_t *info)
{
    if (!info) return -1;
    if (client == 1) {
        UINT n = midiInGetNumDevs();
        if (port < 0 || (UINT)port >= n) return -1;
        MIDIINCAPSA caps;
        if (midiInGetDevCapsA(port, &caps, sizeof(caps)) != MMSYSERR_NOERROR) return -1;
        info->addr.client = 1;
        info->addr.port = (unsigned char)port;
        strncpy(info->name, caps.szPname, sizeof(info->name) - 1);
        info->capability = SND_SEQ_PORT_CAP_READ | SND_SEQ_PORT_CAP_SUBS_READ;
        info->type = SND_SEQ_PORT_TYPE_MIDI_GENERIC;
        return 0;
    } else if (client == 2) {
        UINT n = midiOutGetNumDevs();
        if (port < 0 || (UINT)port >= n) return -1;
        MIDIOUTCAPSA caps;
        if (midiOutGetDevCapsA(port, &caps, sizeof(caps)) != MMSYSERR_NOERROR) return -1;
        info->addr.client = 2;
        info->addr.port = (unsigned char)port;
        strncpy(info->name, caps.szPname, sizeof(info->name) - 1);
        info->capability = SND_SEQ_PORT_CAP_WRITE | SND_SEQ_PORT_CAP_SUBS_WRITE;
        info->type = SND_SEQ_PORT_TYPE_MIDI_GENERIC;
        return 0;
    } else if (seq && client == seq->client_id) {
        std::lock_guard<std::mutex> lock(seq->mtx);
        for (const auto &p : seq->ports) {
            if (p.id == port) {
                info->addr.client = (unsigned char)client;
                info->addr.port = (unsigned char)port;
                strncpy(info->name, p.name.c_str(), sizeof(info->name) - 1);
                info->capability = p.caps;
                info->type = p.type;
                return 0;
            }
        }
    }
    return -1;
}

int snd_seq_query_next_port(snd_seq_t *seq, snd_seq_port_info_t *info)
{
    if (!info) return -1;
    int next_port = info->addr.port + 1;
    if (info->addr.port == 255) next_port = 0;
    return snd_seq_get_any_port_info(seq, info->addr.client, next_port, info);
}

int snd_seq_subscribe_port(snd_seq_t *seq, snd_seq_port_subscribe_t *sub)
{
    if (!seq || !sub) return -1;
    if (sub->sender.client == 1) {
        HMIDIIN h = nullptr;
        if (midiInOpen(&h, sub->sender.port, reinterpret_cast<DWORD_PTR>(win32_midi_in_proc), reinterpret_cast<DWORD_PTR>(seq), CALLBACK_FUNCTION) == MMSYSERR_NOERROR) {
            midiInStart(h);
            std::lock_guard<std::mutex> lock(seq->mtx);
            seq->midi_ins.push_back(h);
        }
    } else if (sub->dest.client == 2) {
        HMIDIOUT h = nullptr;
        if (midiOutOpen(&h, sub->dest.port, 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR) {
            std::lock_guard<std::mutex> lock(seq->mtx);
            seq->midi_outs.push_back(h);
        }
    }
    return 0;
}

int snd_seq_unsubscribe_port(snd_seq_t *, snd_seq_port_subscribe_t *) { return 0; }
int snd_seq_query_port_subscribers(snd_seq_t *, snd_seq_query_subscribe_t *) { return -1; }
int snd_seq_alloc_queue(snd_seq_t *) { return 0; }
int snd_seq_free_queue(snd_seq_t *, int) { return 0; }
int snd_seq_start_queue(snd_seq_t *seq, int, snd_seq_event_t *) { if (seq) seq->start_tick = GetTickCount(); return 0; }
int snd_seq_stop_queue(snd_seq_t *, int, snd_seq_event_t *) { return 0; }

int snd_seq_get_queue_status(snd_seq_t *seq, int q, snd_seq_queue_status_t *status)
{
    if (!status) return -1;
    status->queue = q;
    DWORD elapsed_ms = seq ? (GetTickCount() - seq->start_tick) : 0;
    double ticks_per_ms = seq ? (seq->ppq * 1000.0 / (double)seq->tempo) : 1.0;
    status->tick = static_cast<unsigned int>(elapsed_ms * ticks_per_ms);
    return 0;
}

int snd_seq_get_queue_tempo(snd_seq_t *seq, int q, snd_seq_queue_tempo_t *tempo)
{
    if (!seq || !tempo) return -1;
    tempo->queue = q;
    tempo->tempo = seq->tempo;
    tempo->ppq = seq->ppq;
    tempo->skew = seq->skew;
    tempo->skew_base = seq->skew_base;
    return 0;
}

int snd_seq_set_queue_tempo(snd_seq_t *seq, int, snd_seq_queue_tempo_t *tempo)
{
    if (!seq || !tempo) return -1;
    if (tempo->tempo) seq->tempo = tempo->tempo;
    if (tempo->ppq) seq->ppq = tempo->ppq;
    return 0;
}

int snd_seq_set_queue_timer(snd_seq_t *, int, snd_seq_queue_timer_t *) { return 0; }

int snd_seq_event_input(snd_seq_t *seq, snd_seq_event_t **ev)
{
    if (!seq || !ev) return -1;
    std::lock_guard<std::mutex> lock(seq->mtx);
    if (seq->in_queue.empty()) return -11;
    auto *out = new snd_seq_event_t(seq->in_queue.front());
    seq->in_queue.pop_front();
    *ev = out;
    return 1;
}

int snd_seq_event_input_pending(snd_seq_t *seq, int)
{
    if (!seq) return 0;
    std::lock_guard<std::mutex> lock(seq->mtx);
    return static_cast<int>(seq->in_queue.size());
}

int snd_seq_free_event(snd_seq_event_t *ev)
{
    delete ev;
    return 0;
}

int snd_seq_event_output(snd_seq_t *seq, snd_seq_event_t *ev)
{
    return snd_seq_event_output_direct(seq, ev);
}

int snd_seq_event_output_direct(snd_seq_t *seq, snd_seq_event_t *ev)
{
    if (!seq || !ev) return -1;
    DWORD msg = 0;
    switch (ev->type) {
    case SND_SEQ_EVENT_NOTEON:
        msg = (0x90 | (ev->data.note.channel & 0x0F)) | ((ev->data.note.note & 0x7F) << 8) | ((ev->data.note.velocity & 0x7F) << 16);
        break;
    case SND_SEQ_EVENT_NOTEOFF:
        msg = (0x80 | (ev->data.note.channel & 0x0F)) | ((ev->data.note.note & 0x7F) << 8) | ((ev->data.note.velocity & 0x7F) << 16);
        break;
    case SND_SEQ_EVENT_CONTROLLER:
        msg = (0xB0 | (ev->data.control.channel & 0x0F)) | ((ev->data.control.param & 0x7F) << 8) | ((ev->data.control.value & 0x7F) << 16);
        break;
    case SND_SEQ_EVENT_PGMCHANGE:
        msg = (0xC0 | (ev->data.control.channel & 0x0F)) | ((ev->data.control.value & 0x7F) << 8);
        break;
    case SND_SEQ_EVENT_PITCHBEND: {
        int val = ev->data.control.value + 8192;
        msg = (0xE0 | (ev->data.control.channel & 0x0F)) | ((val & 0x7F) << 8) | (((val >> 7) & 0x7F) << 16);
        break;
    }
    default:
        return 0;
    }
    std::lock_guard<std::mutex> lock(seq->mtx);
    for (HMIDIOUT h : seq->midi_outs) {
        midiOutShortMsg(h, msg);
    }
    return 0;
}

int snd_seq_drain_output(snd_seq_t *) { return 0; }
int snd_seq_drop_input(snd_seq_t *seq) { if (seq) { std::lock_guard<std::mutex> lock(seq->mtx); seq->in_queue.clear(); } return 0; }
int snd_seq_drop_output(snd_seq_t *) { return 0; }
int snd_seq_remove_events(snd_seq_t *, snd_seq_remove_events_t *) { return 0; }
int snd_seq_poll_descriptors_count(snd_seq_t *, short) { return 1; }
int snd_seq_poll_descriptors(snd_seq_t *, struct pollfd *pfds, unsigned int space, short events) {
    if (pfds && space > 0) {
        pfds[0].fd = 0;
        pfds[0].events = events;
        pfds[0].revents = 0;
    }
    return 1;
}
int win32_alsa_poll(struct pollfd *, unsigned long, int timeout) {
    int waited = 0;
    while (true) {
        if (g_last_seq) {
            std::lock_guard<std::mutex> lock(g_last_seq->mtx);
            if (!g_last_seq->in_queue.empty())
                return 1;
        }
        if (timeout == 0 || (timeout > 0 && waited >= timeout))
            return 0;
        Sleep(10);
        waited += 10;
    }
}

struct snd_midi_event {
    int no_status = 0;
};

int snd_midi_event_new(size_t, snd_midi_event_t **rdev) { *rdev = new snd_midi_event(); return 0; }
void snd_midi_event_free(snd_midi_event_t *dev) { delete dev; }
void snd_midi_event_init(snd_midi_event_t *) {}
void snd_midi_event_reset_encode(snd_midi_event_t *) {}
void snd_midi_event_reset_decode(snd_midi_event_t *) {}
void snd_midi_event_no_status(snd_midi_event_t *dev, int on) { if (dev) dev->no_status = on; }
long snd_midi_event_encode(snd_midi_event_t *, const unsigned char *, long count, snd_seq_event_t *ev) {
    if (ev) snd_seq_ev_clear(ev);
    return count;
}
long snd_midi_event_decode(snd_midi_event_t *, unsigned char *buf, long count, const snd_seq_event_t *ev) {
    if (!buf || !ev || count < 3) return 0;
    switch (ev->type) {
    case SND_SEQ_EVENT_NOTEON:
        buf[0] = 0x90 | (ev->data.note.channel & 0x0F);
        buf[1] = ev->data.note.note & 0x7F;
        buf[2] = ev->data.note.velocity & 0x7F;
        return 3;
    case SND_SEQ_EVENT_NOTEOFF:
        buf[0] = 0x80 | (ev->data.note.channel & 0x0F);
        buf[1] = ev->data.note.note & 0x7F;
        buf[2] = ev->data.note.velocity & 0x7F;
        return 3;
    case SND_SEQ_EVENT_CONTROLLER:
        buf[0] = 0xB0 | (ev->data.control.channel & 0x0F);
        buf[1] = ev->data.control.param & 0x7F;
        buf[2] = ev->data.control.value & 0x7F;
        return 3;
    case SND_SEQ_EVENT_PGMCHANGE:
        buf[0] = 0xC0 | (ev->data.control.channel & 0x0F);
        buf[1] = ev->data.control.value & 0x7F;
        return 2;
    case SND_SEQ_EVENT_PITCHBEND: {
        int val = ev->data.control.value + 8192;
        buf[0] = 0xE0 | (ev->data.control.channel & 0x0F);
        buf[1] = val & 0x7F;
        buf[2] = (val >> 7) & 0x7F;
        return 3;
    }
    default:
        return 0;
    }
}
