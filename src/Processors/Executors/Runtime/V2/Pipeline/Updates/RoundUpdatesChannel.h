#pragma once

namespace DB
{

class InputPort;
class OutputPort;

namespace Runtime::V2
{

struct ExecutingProcessor;

/// Connects a port to the execution state of its processor, so that changes of the port are noticed.
template <class PortT>
class RoundUpdatesChannel
{
public:
    RoundUpdatesChannel() = default;
    RoundUpdatesChannel(const RoundUpdatesChannel & other);
    RoundUpdatesChannel & operator=(const RoundUpdatesChannel &) = delete;

    void connect(ExecutingProcessor & owner_, PortT & port_);
    void disconnect();
    [[nodiscard]] bool isConnected() const;
    [[nodiscard]] ExecutingProcessor & getOwner() const;

    void notifyChanges();
    void markDrained();

private:
    PortT * port = nullptr;
    ExecutingProcessor * owner = nullptr;
    bool in_round_updates = false;
};

extern template class RoundUpdatesChannel<InputPort>;
extern template class RoundUpdatesChannel<OutputPort>;

}

}
