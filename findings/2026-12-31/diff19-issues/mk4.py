import json,subprocess,time
C={
 'filesystem_c11':('#include <filesystem>\n#include <cstdio>\nint main(){ std::filesystem::path p("/tmp/x"); std::printf("%zu\\n", p.string().size()); }\n','-std=c++11 -O0'),
 'flat_set_leak':('#include <flat_set>\n#include <cstdio>\nint main(){ std::flat_set<int> s; s.insert(1); std::printf("%zu\\n", s.size()); }\n','-std=c++20 -O0'),
 'memory_resource_leak':('#include <memory_resource>\n#include <cstdio>\nint main(){ std::pmr::monotonic_buffer_resource r; std::printf("%d\\n", r.allocate(4)!=0 ? 1 : 0); }\n','-std=c++14 -O0'),
 'optional_leak':('#include <optional>\n#include <cstdio>\nint main(){ std::optional<int> o(7); std::printf("%d\\n", *o); }\n','-std=c++14 -O0'),
 'sstream_view_leak':('#include <sstream>\n#include <string_view>\n#include <cstdio>\nint main(){ std::stringstream s; s<<"xy"; std::string_view v=s.view(); std::printf("%.*s\\n",(int)v.size(),v.data()); }\n','-std=c++17 -O0'),
 'allocation_result_leak':('#include <memory>\n#include <cstdio>\nint main(){ std::allocation_result<int*> a{}; a.count=3; std::printf("%zu\\n", a.count); }\n','-std=c++11 -O0'),
 'allocator_construct':('#include <memory>\nint main(){ std::allocator<int> a; int* p=a.allocate(1); a.construct(p, 7); a.destroy(p); a.deallocate(p,1); }\n','-std=c++11 -O0'),
 'auto_ptr':('#include <memory>\nint main(){ std::auto_ptr<int> p(new int(5)); return *p - 5; }\n','-std=c++11 -O0'),
 'gc':('#include <memory>\nint main(){ int x=0; std::declare_reachable(&x); std::undeclare_reachable(&x); std::printf("%d\\n", (int)std::get_pointer_safety()); }\n','-std=c++11 -O0'),
 'is_literal_type':('#include <type_traits>\nint main(){ return (int)std::is_literal_type<int>::value - 1; }\n','-std=c++11 -O0'),
}
out={}
for k,(src,opt) in C.items():
    payload={"lang":"c++","sessions":[{"id":1,"language":"c++","source":src,"compilers":[{"id":"g162","options":opt},{"id":"clang2318","options":opt}],"filters":{"execute":False}}]}
    r=subprocess.run(['curl','-s','-m','30','-X','POST','-H','Content-Type: application/json','-d',json.dumps(payload),'https://godbolt.org/api/shortener'],capture_output=True,text=True)
    try: u=json.loads(r.stdout)['url']
    except: u='ERR '+r.stdout[:100]
    out[k]=u; print(k,u); time.sleep(1.5)
json.dump(out,open('/tmp/d19/links_final.json','w'))
