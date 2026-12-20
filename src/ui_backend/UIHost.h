#pragma once

class UIHost
{
public:
    virtual ~UIHost() = default;

    virtual void Init() = 0;
    virtual void OnKeyDown() = 0;
    virtual void OnLoad() = 0;
    virtual void OnRevert() = 0;
    virtual void OnStatsMenuClosed() = 0;
};