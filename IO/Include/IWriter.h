#pragma once
#include "pch.h"

class IWriter {
public:
	virtual ~IWriter() = default;
	virtual void write() const = 0;
	virtual void write(const std::string&) const = 0;
};