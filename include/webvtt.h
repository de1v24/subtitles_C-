#ifndef WEBVTT_H
#define WEBVTT_H

#include "subtitle.h"

class WebVTT : public Subtitle
{
  public:
	bool read(const std::string& filename) override;
	bool write(const std::string& filename) const override;
};

#endif
