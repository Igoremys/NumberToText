#include "number_to_text.hpp"
#include <array>
#include <string>

namespace number_to_text {

    //========================
    // Именованные константы
    //========================
    constexpr size_t DIGIT_COUNT = 10;
    constexpr size_t FORM_COUNT = 3;
    constexpr size_t RANK_COUNT = 5;

    constexpr int TRIPLET_MODULO = 1000;
    constexpr int HUNDRED = 100;
    constexpr int TEN = 10;
    constexpr int TEEN_MIN = 11;
    constexpr int TEEN_MAX = 19;

    //========================
    // Типы
    //========================
    enum class Form : int {
        One,
        Few,
        Many,
        Count
    };

    struct Rank {
        long long divisor;
        std::array<std::wstring, FORM_COUNT> forms;
        std::array<std::wstring, DIGIT_COUNT> units;
    };

    //========================
    // Словари
    //========================
    const std::array<std::wstring, DIGIT_COUNT> UNITS_BASE{ {
        L"", L"", L"", L"три", L"четыре",
        L"пять", L"шесть", L"семь", L"восемь", L"девять"
    } };

    const std::array<std::wstring, DIGIT_COUNT> TEENS{ {
        L"десять", L"одиннадцать", L"двенадцать",
        L"тринадцать", L"четырнадцать",
        L"пятнадцать", L"шестнадцать",
        L"семнадцать", L"восемнадцать", L"девятнадцать"
    } };

    const std::array<std::wstring, DIGIT_COUNT> TENS{ {
        L"", L"", L"двадцать", L"тридцать",
        L"сорок", L"пятьдесят", L"шестьдесят",
        L"семьдесят", L"восемьдесят", L"девяносто"
    } };

    const std::array<std::wstring, DIGIT_COUNT> HUNDREDS{ {
        L"", L"сто", L"двести", L"триста",
        L"четыреста", L"пятьсот", L"шестьсот",
        L"семьсот", L"восемьсот", L"девятьсот"
    } };

    const std::array<Form, DIGIT_COUNT> FORMS_REGULAR{ {
        Form::Many, Form::One, Form::Few, Form::Few, Form::Few,
        Form::Many, Form::Many, Form::Many, Form::Many, Form::Many
    } };

    const std::array<std::array<Form, DIGIT_COUNT>, 2> FORM_TABLE{ {
        {FORMS_REGULAR[0], FORMS_REGULAR[1], FORMS_REGULAR[2], FORMS_REGULAR[3], FORMS_REGULAR[4],
         FORMS_REGULAR[5], FORMS_REGULAR[6], FORMS_REGULAR[7], FORMS_REGULAR[8], FORMS_REGULAR[9]},
        {Form::Many, Form::Many, Form::Many, Form::Many, Form::Many,
         Form::Many, Form::Many, Form::Many, Form::Many, Form::Many}
    } };

    //========================
    // Разряды
    //========================
    const std::array<Rank, RANK_COUNT> RANKS{ {
        {1'000'000'000'000LL, {L"триллион", L"триллиона", L"триллионов"},
         {L"", L"один", L"два", L"три", L"четыре", L"пять", L"шесть", L"семь", L"восемь", L"девять"}},
        {1'000'000'000LL,     {L"миллиард", L"миллиарда", L"миллиардов"},
         {L"", L"один", L"два", L"три", L"четыре", L"пять", L"шесть", L"семь", L"восемь", L"девять"}},
        {1'000'000LL,         {L"миллион", L"миллиона", L"миллионов"},
         {L"", L"один", L"два", L"три", L"четыре", L"пять", L"шесть", L"семь", L"восемь", L"девять"}},
        {1'000LL,             {L"тысяча", L"тысячи", L"тысяч"},
         {L"", L"одна", L"две", L"три", L"четыре", L"пять", L"шесть", L"семь", L"восемь", L"девять"}},
        {1LL,                 {L"", L"", L""},
         {L"", L"один", L"два", L"три", L"четыре", L"пять", L"шесть", L"семь", L"восемь", L"девять"}}
    } };

    //========================
    // Вспомогательные функции
    //========================

    void append(std::wstring& result, const std::wstring& word) {
        const size_t space_count = static_cast<size_t> (!result.empty() && !word.empty());
        result.append(space_count, L' ');
        result.append(word);
    }

    Form get_form(int value) {
        const int d1 = value % TEN;
        const int d2 = value % HUNDRED;
        const int is_teen = static_cast<int>(d2 >= TEEN_MIN && d2 <= TEEN_MAX);
        return FORM_TABLE[is_teen][d1];
    }

    std::wstring triplet(int value, const Rank& rank) {
        std::wstring result;

        const int h = value / HUNDRED;
        const int t = (value / TEN) % TEN;
        const int u = value % TEN;
        const int is_teen = static_cast<int>(t == 1);

        append(result, HUNDREDS[h]);

        const std::wstring* sources[2] = { TENS.data() + t, TEENS.data() + u };
        append(result, *sources[is_teen]);

        const size_t unit_len = rank.units[u].length();
        append(result, rank.units[u].substr(0, static_cast<size_t>(1 - is_teen) * unit_len));

        return result;
    }

    //========================
    // Основная функция
    //========================

    std::wstring convert(long long value) {
        const bool negative = (value < 0);
        value = static_cast<long long>((!negative * value) + (negative * -value));

        std::wstring result;
        static const std::wstring signs[2] = { L"", L"минус" };
        append(result, signs[static_cast<size_t>(negative)]);

        for (const auto& rank : RANKS) {
            const int part = static_cast<int>((value / rank.divisor) % TRIPLET_MODULO);
            const size_t exists = static_cast<size_t>(part != 0);

            const std::wstring trip_str = triplet(part, rank);
            const Form form = get_form(part);
            const std::wstring form_str = rank.forms[static_cast<size_t>(form)];

            // Маскирование нулевых разрядов
            append(result, trip_str.substr(0, exists * trip_str.length()));
            append(result, form_str.substr(0, exists * form_str.length()));
        }

        // ИСПРАВЛЕНИЕ: append(str, pos, len) вместо append(str, count)
        static const std::wstring zero = L"ноль";
        result.append(zero, 0, static_cast<size_t>(result.empty()) * zero.size());

        return result;
    }

} 