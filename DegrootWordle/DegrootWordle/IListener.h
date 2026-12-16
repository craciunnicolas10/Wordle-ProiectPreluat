#pragma once

class IListener
{
public:
	virtual ~IListener() = default;
	virtual void OnChange() = 0;
};