# cppreference: links inside example code — are they possible in the current renderer?

2026-12-24, HP. Question from the operator: "others' examples have clickable links inside the code
(e.g. std::thread in the stop_source example); should our examples add them?"

## Measured facts

1. **An older snapshot of cppreference DID auto-link identifiers inside example code.**
   Local dump `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/execution.html` renders
   `std::jthread` inside the example `<pre>` as
   `<a href="thread/jthread.html"><span class="kw3258">std::<span class="me2">jthread</span></span></a>`
   (GeSHi highlighter CSS classes `kw3258`/`me2`, `<pre class="de1">`).
   The wikitext of that page (revid 181104, 2025-02-25) is plain `std::jthread` — no link
   markup — so the link was produced by the server-side GeSHi highlighter.

2. **The live site (2026-12) does NOT.** Live page `https://en.cppreference.com/w/cpp/execution`
   now uses Pygments (`mw-highlight mw-highlight-lang-cpp`, `<pre>` with `class="n"` spans);
   count of `<a href>` inside every `<pre>` on the page = 0 (checked via the parse API and
   a logged-in fetch). Same 0 result for cpp/comment, cpp/ranges, cpp/chrono, cpp/regex,
   cpp/algorithm, and 20+ other current pages (cpp/thread/stop_source/request_stop,
   cpp/container/vector, cpp/utility/expected, …).
   → the identifier links the operator remembers come from the OLD renderer, and are gone
   from today's pages.

3. **Link markup inside `|code=` breaks the code block.** Tests saved to
   `User:Nickhuang99/sandbox` (now blanked again):
   - `[[cpp/thread/thread|std::thread]]` → rendered as literal `[[cpp/thread/thread|std::thread]]`
   - `{{lc|std::thread}}` → literal `<span class="t-lc">[[cpp/thread/thread|std::thread]]</span>`
   - `{{ltt std|cpp/thread/thread}}` → literal `[[cpp/thread/thread|<tt>std::thread</tt>]]`
   - `{{tt|std::thread}}` → literal `<code>std::thread</code>`
   Pygments highlights whatever text is fed to it; templates/markup are not expanded inside
   `|code=` (they are escaped as text).

## Conclusion / action

- Do **not** put wiki-link markup inside `|code=`: it corrupts the example and still does not
  produce a clickable link (the current renderer has no autolink step).
- Our examples stay plain code + the `See also` section (which is where the linked
  `dsc` entries live). Nothing to change in existing examples on this point.
