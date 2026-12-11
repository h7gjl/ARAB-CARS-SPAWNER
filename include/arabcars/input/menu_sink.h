#pragma once

namespace arab_cars {
namespace input {

// Receives semantic menu events. Implementations must not call game natives
// from the input polling thread; enqueue work for the appropriate consumer.
class MenuSink {
public:
    virtual ~MenuSink() = default;
    virtual void on_open() = 0;
    virtual void on_close() = 0;
    virtual void on_next() = 0;
    virtual void on_previous() = 0;
    virtual void on_select() = 0;
    virtual void on_back() = 0;
};

} // namespace input
} // namespace arab_cars
