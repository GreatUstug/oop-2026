#include <map>
#include <string>
#include <iostream>

const std::string START_HTML_CODE = "&";
const std::string END_HTML_CODE = ";";

const std::map<std::string, std::string> HTML_CODES = {
	{ "apos", "'" },
	{ "quot", "\"" },
	{ "amp", "&" },
	{ "lt", "<" },
	{ "gt", ">" },
};
//&apos;&abc
std::string HtmlDecode(const std::string& html);

void DecodingHTML()
{
	std::string html;
	std::getline(std::cin, html);
	std::cout << HtmlDecode(html) << std::endl;
}

std::string HtmlDecode(const std::string& html)
{
	std::string result;
	result.reserve(html.size());

	size_t pos = 0;
	size_t startPos = 0;
	size_t endPos = 0;

	while ((startPos = html.find(START_HTML_CODE, pos)) != std::string::npos
		&& (endPos = html.find(END_HTML_CODE, startPos)) != std::string::npos)
	{
		result.append(html, pos, startPos - pos);

		auto start = startPos + START_HTML_CODE.length();
		auto length = endPos - start;

		std::string code(html.data() + start, length);

		auto specCh = HTML_CODES.find(code);

		if (specCh != HTML_CODES.end())
		{
			result.append(specCh->second);
			pos = endPos + END_HTML_CODE.length();
		}
		else
		{
			result.append(START_HTML_CODE);
			pos = startPos + START_HTML_CODE.length();
		}
	}

	result.append(html, pos);
	return result;
}