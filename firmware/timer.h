struct AvrTimer8BitRegisterFile {
  uint8_t tccra;
  uint8_t tccrb;
  uint8_t tcnt;
  uint8_t ocra;
  uint8_t ocrb;
};

static_assert(sizeof(AvrTimer8BitRegisterFile) == 5U);

struct AvrTimer16BitRegisterFile {
  uint8_t tccra;
  uint8_t tccrb;
  uint8_t tccrc;
  uint8_t res;
  uint16_t tcnt;
  uint16_t icr;
  uint16_t ocra;
  uint16_t ocrb;
};

static_assert(sizeof(AvrTimer16BitRegisterFile) == 12U);

class AvrTimerBase {
public:
  enum class Resolution {
    k62_5ns,
    k500ns,
    k4us,
    k16us,
    k64us,
  };

  AvrTimerBase(uintptr_t base, Resolution res) : base_{ base }, res_{ res } {};

  virtual void setResolution(Resolution res) = 0;

  virtual bool setOutputCompareA() = 0;

  virtual bool setOutputCompareB() = 0;

protected:
  const uintptr_t base_;
  const Resolution res_{};
};

class Avr8BitTimerDev : public AvrTimerBase {
public:
  Avr8BitTimerDev(uintptr_t base, Resolution res) : AvrTimerBase(base, res) {
  }

private:
  volatile AvrTimer8BitRegisterFile *toRegisterFile() const {
    return reinterpret_cast<volatile AvrTimer8BitRegisterFile *>(base_);
  }
};

class Avr16BitTimerDev : public AvrTimerBase {
public:
  Avr16BitTimerDev(uintptr_t base, Resolution res) : AvrTimerBase(base, res) {
  }

private:
  volatile AvrTimer16BitRegisterFile *toRegisterFile() const {
    return reinterpret_cast<volatile AvrTimer16BitRegisterFile *>(base_);
  }
};

class App {
public:
private:
};

#if 0

/**/

namespace timer {

/* the clock period is about 15us */
void init(Resolution res) {
  
}
};

class TimeoutDev {
public:
  bool registerTimeout(Timeout& timeout) {
    return false;
  }

  bool unregisterTimeout(Timeout& timeout) {
    return false;
  }

private:

  void setIsr() {
    CriticalSection crit{};
  }

  void restart(unsigned int delta_usec) {
    Timer timer_last{};

    current = &timer_last;

    /* delta ms have elapsed, subtract from the counters */
    for (size_t i{}; i < ARRAY_SIZE(timers_); i++) {
      if (!timers_[i])
        continue;

      if (!timers_[i]->pending())
        continue;

      if (delta < timers_[i]->uSec()) {
        /* unexpired */
        timers_[i]->msec -= delta;
        if (timers_[i]->uSec() < current_->uSec())
          current_ = timers_[i];
      } else {
        /* expired */

        timers[i]->pending = false;
      }
    }

    /* do we not need to start any timers? */
    if (!current->pending()) {
      current_ = nullptr;
      return;
    }

    setIsr(current_->uSec());
    __s_timer_start(ctx, ctx->timer_current->msec);
  }

  /* this is the external timer start function  */
  void start(Timer &t, unsigned int usec) {
    CriticalSection crit{};

    /* clip the input value */
    // if (usec > __s_timer_dev_max_ms(ctx->dev))
    //   ms = __s_timer_dev_max_ms(ctx->dev);

    t->msec = ms;
    t->pending = true;

    if (!current_) {
                /* no timers currently running */
                current_ = t;
                __s_timer_start(ctx, ctx->timer_current->msec);
        } else {
                /* find the next shortest timer and start */
                s_timer_restart(ctx, __s_timer_dev_now_ms(ctx->dev));
        }

        __s_timer_dev_isr_enable(ctx->dev);
}

  unsigned int msec_;
  struct s_timer *current_;
  Timer *timers_[1]{};
};

class Timeout {
public:
  typedef void (*timeout_cb)(Timeout& timeout);

  Timeout() {
  }

  ~Timer() {
    /* unregister this timer with the framework */
    cancel();
  }

  bool pending() const {
    return pending_;
  }

  bool 

  bool start() {
    TimeoutDev::registerTimer(this);
  }

  void cancel() {
    TimeoutDev::unregisterTimer(this);
  }

private:
  unsigned int msec_{UINT_MAX};
  timeout_cb cb_{};
  void *cb_arg_{};
  bool pending_{};
};

static void __s_timer_start(struct s_timer_context *ctx, uint32_t ms) {
        __s_timer_dev_isr_disable(ctx->dev);
        __s_timer_dev_stop(ctx->dev);

        __s_timer_dev_reset(ctx->dev);
        __s_timer_dev_set(ctx->dev, ms);
        ctx->timer_msec = ms;

        __s_timer_dev_isr_reset(ctx->dev);
        __s_timer_dev_isr_enable(ctx->dev);
        __s_timer_dev_start(ctx->dev);
}

inline void s_timer_restart(struct s_timer_context *ctx, uint32_t delta) {
        static struct s_timer timer_last = {
                .pending = false,
                .msec = UINT32_MAX,
                .ready = false,
                .cb = NULL,
        };

        ctx->timer_current = &timer_last;

        /* delta ms have elapsed, subtract from the counters */
        for (int i = 0; i < ctx->n_timers; i++) {
                if (!ctx->timers[i])
                        continue;

                if (!ctx->timers[i]->pending || ctx->timers[i]->ready)
                        continue;

                if (delta < ctx->timers[i]->msec) {
                        /* unexpired */
                        ctx->timers[i]->msec -= delta;
                        if (ctx->timers[i]->msec < ctx->timer_current->msec)
                                ctx->timer_current = ctx->timers[i];
                } else {
                        /* expired */
                        ctx->timers[i]->pending = false;
                        ctx->timers[i]->ready = true;
                }
        }

        /* do we not need to start any timers? */
        if (!ctx->timer_current->pending) {
                ctx->timer_current = NULL;
                return;
        }

        __s_timer_start(ctx, ctx->timer_current->msec);
}

void s_timer_init(struct s_timer_context *ctx) {
        __s_timer_dev_init(ctx->dev);
}

void s_timer_start(struct s_timer_context *ctx, struct s_timer *t, uint32_t ms) {
        __s_timer_dev_isr_disable(ctx->dev);

        /* clip the input value */
        if (ms > __s_timer_dev_max_ms(ctx->dev))
                ms = __s_timer_dev_max_ms(ctx->dev);

        t->msec = ms;
        t->ready = false;
        t->pending = true;

        if (!ctx->timer_current) {
                /* no timers currently running */
                ctx->timer_current = t;
                __s_timer_start(ctx, ctx->timer_current->msec);
        } else {
                /* find the next shortest timer and start */
                s_timer_restart(ctx, __s_timer_dev_now_ms(ctx->dev));
        }

        __s_timer_dev_isr_enable(ctx->dev);
}

void s_timer_stop(struct s_timer_context *ctx, struct s_timer *t) {
        __s_timer_dev_isr_disable(ctx->dev);

        if (!t->pending)
                goto out;

        t->pending = false;

        if (t == ctx->timer_current)
                s_timer_restart(ctx, __s_timer_dev_now_ms(ctx->dev));

out:
        __s_timer_dev_isr_enable(ctx->dev);
}

void s_timer_isr_service(struct s_timer_context *ctx) {
        s_timer_restart(ctx, ctx->timer_msec);
        __s_timer_dev_isr_reset(ctx->dev);
}

void s_timer_service(struct s_timer_context *ctx) {
        for (int i = 0; i < ctx->n_timers; i++) {
                if (!ctx->timers[i])
                        continue;

                if (!ctx->timers[i]->ready || !ctx->timers[i]->cb)
                        continue;

                ctx->timers[i]->ready = false;
                ctx->timers[i]->cb(ctx->timers[i]);
        }
}

#endif

static_assert(sizeof(unsigned int) == 2);

