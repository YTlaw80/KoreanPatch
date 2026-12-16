// Arguments: locally supplied 9.3.0 dictionary gzip and the output of tools/megahack-language.py.
#include "../src/megahack-dictionary.hpp"
#include <cassert>
#include <fstream>
#include <iostream>
std::string readFile(char const* path) {
    std::ifstream input(path,std::ios::binary);
    assert(input);
    return {std::istreambuf_iterator<char>(input),{}};
}
int main(int argc,char** argv) {
    namespace dict=ko::mega::dictionary;
    assert(argc==3);
    auto source=readFile(argv[1]);
    auto expected=matjson::parse(readFile(argv[2])).unwrap();
    assert(expected.size()==818);
    for(auto chunk:{dict::plainSize,size_t(4096),size_t(127)}) {
        std::string output(dict::plainSize+1,'\0');
        z_stream stream{};
        stream.next_in=reinterpret_cast<Bytef*>(source.data());
        stream.avail_in=source.size();
        assert(inflateInit2(&stream,31)==Z_OK);
        dict::applied=false;
        int status;
        do {
            stream.next_out=reinterpret_cast<Bytef*>(output.data()+stream.total_out);
            stream.avail_out=std::min(chunk,output.size()-stream.total_out);
            status=dict::readDictionary(&stream,Z_NO_FLUSH);
        } while(status==Z_OK);
        assert(status==Z_STREAM_END && stream.total_out==dict::plainSize);
        assert(inflateEnd(&stream)==Z_OK);
        output.resize(dict::plainSize);
        auto doc=matjson::parse(output).unwrap();
        if(chunk==127) {
            assert(!dict::applied && doc["dict"]["ko-KR"].size()==791);
        } else {
            auto& ko=doc["dict"]["ko-KR"];
            std::cout<<ko.size()<<" entries, chunk size "<<chunk<<std::endl;
            assert(dict::applied && ko.size()==818);
            for(auto const& val:expected) assert(ko[val.getKey().value()]==val);
            std::ofstream("patched-test.json")<<output;
        }
        if(chunk==4096) source[4]^=1; // Valid gzip, different timestamp and fingerprint.
    }
}
