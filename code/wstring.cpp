/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

/****************************************************************************\
*        C O N F I D E N T I A L --- W E S T W O O D   S T U D I O S         *
******************************************************************************
Project Name: Carpenter  (The RedAlert ladder creator)
File Name   : string.cpp
Author      : Neal Kettler
Start Date  : June 1, 1997
Last Update : June 17, 1997

A fairly typical string class.  This string class always copies any input
string to it's own memory (for assignment or construction).
\***************************************************************************/

#include "always.h"

#include "wstring.h"

#include "win.h"

#include <cctype>
#include <cstring>


Wstring::Wstring(void) :str(NULL)
{
}


Wstring::Wstring(IN char const* string) :str(NULL)
{
	set(string);
}


Wstring::Wstring(IN const Wstring& other) :str(NULL)
{
	if (other.str != NULL)
	{
		str = new char[strlen(other.str) + 1];
		strcpy(str, other.str);
	}
}


Wstring::~Wstring(void)
{
	clear();
}


bool Wstring::operator==(IN char const* other) const
{
	if ((str == NULL) && (other == NULL))
		return(TRUE);
	if (strcmp(str, other) != 0)
		return(FALSE);
	else
		return(TRUE);
}


bool Wstring::operator==(IN Wstring const& other) const
{
	if ((str == NULL) && (other.str == NULL))
		return(TRUE);

	if ((str == NULL) || (other.str == NULL))
		return(FALSE);

	if (strcmp(str, other.str) != 0)
		return(FALSE);
	else
		return(TRUE);
}


bool Wstring::operator!=(IN char const* other) const
{
	if (strcmp(str, other) != 0)
		return(TRUE);
	else
		return(FALSE);
}


bool Wstring::operator!=(IN Wstring const& other) const
{
	if ((str == NULL) && (other.str == NULL))
		return(FALSE);

	if ((str == NULL) || (other.str == NULL))
		return(TRUE);

	if (strcmp(str, other.str) != 0)
		return(TRUE);
	else
		return(FALSE);
}


Wstring& Wstring::operator=(char const* other)
{
	set(other);
	return(*this);
}


Wstring& Wstring::operator=(IN Wstring const& other)
{
	if (*this == other)
		return(*this);

	set(other.get());
	return(*this);
}


char Wstring::cat(IN char const* s)
{
	char* oldStr;
	unsigned int   len;

	if (s == NULL)   // it's OK to cat nothing
		return(TRUE);

	// Save the contents of the string.
	oldStr = str;

	// Determine the length of the resultant string.
	len = strlen(s) + 1;
	if (oldStr)
		len += strlen(oldStr);

	// Allocate memory for the new string.
	str = new char[(len * sizeof(char))];

	// Copy the contents of the old string and concatenate the passed
	// string.
	if (oldStr)   strcpy(str, oldStr);
	else         str[0] = 0;

	strcat(str, s);

	// delete the old string.
	if (oldStr)
		delete[](oldStr);

	return(TRUE);
}


char Wstring::cat(unsigned int size, IN char const* s)
{
	char* oldStr;
	unsigned int   len;

	// Save the contents of the string.
	oldStr = str;

	// Determine the length of the resultant string.
	len = size + 1;
	if (oldStr)
		len += strlen(oldStr);

	// Allocate memory for the new string.
	str = new char[(len * sizeof(char))];

	// Copy the contents of the old string and concatenate the passed
	// string.
	if (oldStr)
		strcpy(str, oldStr);
	else
		str[0] = 0;

	strncat(str, s, size);

	// delete the old string.
	if (oldStr)
		delete[](oldStr);

	return(TRUE);
}


char Wstring::cat(IN Wstring const& other)
{
	return(cat(other.get()));
}


Wstring& Wstring::operator+=(IN char const* string)
{
	cat(string);
	return(*this);
}


Wstring& Wstring::operator+=(IN Wstring const& other)
{
	cat(other.get());
	return(*this);
}


Wstring Wstring::operator+(IN char const* string) const
{
	Wstring temp = *this;
	temp.cat(string);
	return(temp);
}


Wstring Wstring::operator+(IN Wstring const& s) const
{
	Wstring temp = *this;
	temp.cat(s);
	return(temp);
}


//
// This function deletes 'count' characters indexed by `pos' from the Wstring.
// If `pos'+'count' is > the length of the array, the last 'count' characters
// of the string are removed.  If an error occurs, FALSE is returned.
// Otherwise, TRUE is returned.  Note: count has a default value of 1.
//
//
char Wstring::remove(int pos, int count)
{
	char* s;
	int   len;


	len = (int)strlen(str);

	if (pos + count > len)
		pos = len - count;
	if (pos < 0)
	{
		count += pos;    // If they remove before 0, ignore up till beginning
		pos = 0;
	}
	if (count <= 0)
		return(FALSE);

	s = new char[len - count + 1];

	// put nulls on both ends of substring to be removed
	str[pos] = 0;
	str[pos + count - 1] = 0;

	strcpy(s, str);
	strcat(s, &(str[pos + count]));
	delete[](str);
	str = s;

	return(TRUE);
}


// Remove all instances of a char from the string
char Wstring::removeChar(char c)
{
	int     len = 0;
	char* cptr = NULL;
	char    removed = FALSE;

	if (str == NULL)
		return(FALSE);

	len = strlen(str);
	while ((cptr = strchr(str, c)) != NULL)
	{
		memmove(cptr, cptr + 1, len - 1 - ((int)(cptr - str)));
		len--;
		str[len] = 0;
		removed = TRUE;
	}
	if (removed)
	{
		char* newStr = new char[strlen(str) + 1];
		strcpy(newStr, str);
		delete[](str);
		str = newStr;
	}
	return(removed);
}


void Wstring::removeSpaces(void)
{
	removeChar(' ');
	removeChar('\t');
}


void Wstring::clear(void)
{
	if (str)
		delete[](str);
	str = NULL;
}


void Wstring::setSize(int size)
{
	clear();
	if (size < 0)
		return;
	str = new char[size];
	memset(str, 0, size);
}


/// <summary>
/// Pads the text with spaces. The buffer needs len + 1 bytes.
/// </summary>
void Wstring::cellCopy(char* dest, unsigned int len) const
{
	unsigned int i;

	strncpy(dest, str, len);
	for (i = (unsigned int)strlen(str); i < len; i++)
		dest[i] = ' ';
	dest[len] = 0;
}


char* Wstring::get(void) const
{
	if (!str)
		return((char *)"");
	return(str);
}


char Wstring::get(unsigned int index)
{
	if (index < strlen(str))
		return(str[index]);
	return(0);
}


unsigned int Wstring::length(void) const
{
	if (str == NULL)
		return(0);
	return((unsigned int)strlen(str));
}


// Insert at given position and shift old stuff to right
char Wstring::insert(char const* instring, unsigned int pos)
{
	if (str == NULL)
		return(set(instring));
	if (pos > strlen(str))
		pos = strlen(str);
	char* newstr = new char[strlen(str) + strlen(instring) + 1];
	memset(newstr, 0, strlen(str) + strlen(instring) + 1);
	strcpy(newstr, str);
	// move the old data out of the way
	int bytes = strlen(str) + 1 - pos;
	memmove(newstr + pos + strlen(instring), newstr + pos, bytes);
	// move the new data into place
	memmove(newstr + pos, instring, strlen(instring));
	delete[](str);
	str = newstr;
	return(TRUE);
}


// This function inserts the character specified by `k' into the string at the
// position indexed by `pos'.  If `pos' is >= the length of the string, it is
// appended to the string.  If an error occurs, FALSE is returned.  Otherwise,
// TRUE is returned.
char Wstring::insert(char k, unsigned int pos)
{
	char* s;
	unsigned int   len;
	char     c[2];

	if (!str)
	{
		c[0] = k;
		c[1] = 0;
		return(set(c));
	}

	len = (unsigned int)strlen(str);

	if (pos > len)
		pos = len;

	s = (char*)new char[(len + 2)];

	c[0] = str[pos];
	str[pos] = 0;
	c[1] = 0;
	strcpy(s, str);
	str[pos] = c[0];
	c[0] = k;
	strcat(s, c);
	strcat(s, &(str[pos]));
	delete[](str);
	str = s;

	return(TRUE);
}


// This function replaces any occurences of the string pointed to by
// `replaceThis' with the string pointed to by `withThis'.  If an error
// occurs, FALSE is returned.  Otherwise, TRUE is returned.
char Wstring::replace(char const* replaceThis, char const* withThis)
{
	Wstring  dest;
	char* foundStr, * src;
	unsigned int   len;

	src = get();
	while (src && src[0])
	{
		foundStr = strstr(src, replaceThis);
		if (foundStr)
		{
			len = (unsigned int)(foundStr - src);
			if (len)
			{
				if (!dest.cat(len, src))
					return(FALSE);
			}
			if (!dest.cat(withThis))
				return(FALSE);
			src = foundStr + strlen(replaceThis);
		}
		else
		{
			if (!dest.cat(src))
				return(FALSE);

			src = NULL;
		}
	}
	return(set(dest.get()));
}


char Wstring::set(IN char const* s)
{
	unsigned int len;

	clear();

	len = (unsigned int)strlen(s) + 1;

	str = new char[len];
	strcpy(str, s);

	return(TRUE);
}


char Wstring::set(char c, unsigned int index)
{
	if (index >= (unsigned int)strlen(str))
		return(FALSE);

	str[index] = c;

	return(TRUE);
}


char Wstring::set(unsigned int size, IN char const* string)
{
	unsigned int len;

	clear();
	len = size + 1;

	str = new char[len];

	// Copy the bytes in the string, and NULL-terminate it.
	strncpy(str, string, size);
	str[size] = 0;

	return(TRUE);
}


// This function converts all alphabetical characters in the string to lower
// case.
void Wstring::toLower(void)
{
	unsigned int i;

	for (i = 0; i < length(); i++)
	{
		if ((str[i] >= 'A') && (str[i] <= 'Z'))
			str[i] = tolower(str[i]);
	}
}


// This function converts all alphabetical characters in the string to upper
// case.
void Wstring::toUpper(void)
{
	unsigned int i;

	for (i = 0; i < length(); i++)
	{
		if ((str[i] >= 'a') && (str[i] <= 'z'))
			str[i] = toupper(str[i]);
	}
}


//  This function truncates the string so its length will match the specified
// `len'.  If an error occurs, FALSE is returned.  Otherwise, TRUE is returned.
char Wstring::truncate(unsigned int len)
{
	Wstring tmp;
	if (!tmp.set(len, get()) || !set(tmp.get()))
		return(FALSE);
	return(TRUE);
}


// Truncate the string after the character 'c' (gets rid of 'c' as well)
//   Do nothing if 'c' isn't in the string
char Wstring::truncate(char c)
{
	int  len;

	if (str == NULL)
		return(FALSE);

	char* cptr = strchr(str, c);
	if (cptr == NULL)
		return(FALSE);
	len = (int)(cptr - str);
	truncate((unsigned int)len);
	return(TRUE);
}


// Get a token from this string that's seperated by one or more
//  chars from the 'delim' string , start at offset & return offset
int Wstring::getToken(int offset, char const* delim, Wstring& out) const
{
	int i;
	int start;
	int stop;

	if (offset < 0)
		return(-1);

	for (i = offset; i < (int)length(); i++) {
		if (strchr(delim, str[i]) == NULL)
			break;
	}
	if (i >= (int)length())
		return(-1);
	start = i;

	for (; i < (int)length(); i++) {
		if (strchr(delim, str[i]) != NULL)
			break;
	}
	stop = i - 1;
	out.set(str + start);
	out.truncate((unsigned int)stop - start + 1);
	return(stop + 1);
}


// Get the first line of text after offset.  Lines are terminated by '\r\n' or '\n'
int Wstring::getLine(int offset, Wstring& out) const
{
	int i;
	int start;
	int stop;

	start = i = offset;
	if (start >= (int)length())
		return(-1);

	for (; i < (int)length(); i++) {
		if (strchr("\r\n", str[i]) != NULL)
			break;
	}
	stop = i;
	if ((str[stop] == '\r') && (str[stop + 1] == '\n'))
		stop++;

	out.set(str + start);
	out.truncate((unsigned int)stop - start + 1);
	return(stop + 1);
}
