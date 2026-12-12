#ifndef DISCTAG_H
#define DISCTAG_H

#include <string>
#include <cwctype>

/*
 * PS2 partition names (and what OPL shows) only keep the first characters of a title, so multi-disc
 * games such as "Shadow Hearts 2 - Covenant [Disc 1]" and "... [Disc 2]" end up with the same visible
 * name and one of them goes missing. If a long title ends in a disc tag, move the tag to the front:
 *     "Shadow Hearts 2 - Covenant [Disc 2]"  ->  "[Disc 2] Shadow Hearts 2 - Covenant"
 * Titles that are short enough, or that do not end in a "[Disc N]" / "(Disc N)" tag, are returned unchanged.
 * See https://github.com/israpps/HDL-Batch-installer/issues/98
 */
inline std::wstring MoveDiscTagToFront(const std::wstring& title, size_t limit = 17)
{
    std::wstring t = title;
    while (!t.empty() && t.back() == L' ') t.pop_back();
    if (t.size() <= limit) return title;

    const wchar_t close = t.back();
    if (close != L']' && close != L')') return title;
    const wchar_t open = (close == L']') ? L'[' : L'(';
    const size_t pos = t.find_last_of(open);
    if (pos == std::wstring::npos) return title;

    std::wstring tag = t.substr(pos + 1, t.size() - pos - 2);
    // accept "Disc 1", "Disc1", "Disk 2" (any letter case), with a number of 1 or 2 digits
    if (tag.size() < 5) return title;
    std::wstring word;
    for (size_t i = 0; i < 4; ++i) word += static_cast<wchar_t>(std::towlower(tag[i]));
    if (word != L"disc" && word != L"disk") return title;
    size_t i = 4;
    if (i < tag.size() && tag[i] == L' ') ++i;
    const size_t digits = tag.size() - i;
    if (digits < 1 || digits > 2) return title;
    for (size_t j = i; j < tag.size(); ++j)
        if (tag[j] < L'0' || tag[j] > L'9') return title;

    std::wstring base = t.substr(0, pos);
    while (!base.empty() && base.back() == L' ') base.pop_back();
    if (base.empty()) return title;

    return L"[" + tag + L"] " + base;
}

#endif // DISCTAG_H
