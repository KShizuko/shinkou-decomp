#ifndef	DBTEXT_H
#define DBTEXT_H

#include <string>

class CDbText
{
public:
	explicit CDbText(const char* pszText)
	{
		for(; pszText && *pszText; pszText++)
		{
			if(*pszText == '\\' || *pszText == '\'' || *pszText == '"')
				m_str += '\\';
			m_str += *pszText;
		}
	}
	const char*	Str() const		{ return m_str.c_str(); }
private:
	std::string	m_str;
};

#endif
