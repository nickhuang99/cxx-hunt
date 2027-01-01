# cppref 账号被 block（2027-01-01 14:54 UTC 起，Block ID #912）

实测（2027-01-02 00:2xZ，GET https://en.cppreference.com/w/index.php?title=cpp/io/basic_streambuf/gbump&action=edit）：
- "You do not have permission to edit this page … The block was made by Cubbi. The reason given is: 204 new examples in 8 hours, all of which need correcting. Hold on until reviewers catch up. Start of block: 14:54, January 1, 2027. Expiration of block: 14:54, July 1, 2027. Intended blockee: Nickhuang99. Block ID #912."
- User_talk:Nickhuang99 三条：① 24 Dec 2026 HTML escape sequences（已修）；② 27 Dec 2026 + 1 Jan 2027 `p=true`（Possible output）被机械加到所有 example（Cubbi: 今日 76 例 59 例不需要；再后 204 例）；③ 27 Dec 2026 "show use, not library unit tests"。
- 处理：已在 User talk:Nickhuang99 回帖致歉并承诺停止错误 p=true、不请求解封（submit 200，raw 回读 3085B 已写入）。**不再尝试写入任何 cppref 页面**；batch28（8 页 examples 已备 + 8 编译器矩阵全 ok）**暂停提交**，等解封/维护者放行。

实测时间 2027-01-02 00:26Z；通知 PM。
