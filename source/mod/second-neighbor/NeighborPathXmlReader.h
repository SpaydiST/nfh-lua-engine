#pragma once
// Test-only: reads the retired XML schedule syntax so the stock tables and the
// old regression fixtures can still be compared with the JSON/NSC compilers.
// Production code does not include this file.
#include <xmllite.h>
#include <wrl/client.h>
#pragma comment(lib,"xmllite.lib")
#pragma comment(lib,"ole32.lib")
namespace NeighborPathXml {
static bool attributes(IXmlReader* reader,Attributes& out) {
    for(HRESULT hr=reader->MoveToFirstAttribute();hr!=S_FALSE;hr=reader->MoveToNextAttribute()) {
        if(FAILED(hr))return false;
        const wchar_t *name=nullptr,*value=nullptr,*uri=nullptr; UINT n=0,v=0,u=0;
        if(FAILED(reader->GetLocalName(&name,&n))||FAILED(reader->GetNamespaceUri(&uri,&u))||u
            ||FAILED(reader->GetValue(&value,&v))||v>512||!out.emplace(std::wstring(name,n),std::wstring(value,v)).second)return false;
    }
    return SUCCEEDED(reader->MoveToElement());
}
static bool parse(const std::string& bytes,const std::wstring& level,Config& out,std::string& error) {
    using Microsoft::WRL::ComPtr;
    if(bytes.empty()||bytes.size()>limit)return fail(error,"empty XML or file exceeds 1 MiB");
    ComPtr<IStream> stream; ComPtr<IXmlReader> reader; ULONG wrote=0;
    if(FAILED(CreateStreamOnHGlobal(nullptr,TRUE,stream.GetAddressOf()))
        ||FAILED(stream->Write(bytes.data(),static_cast<ULONG>(bytes.size()),&wrote))||wrote!=bytes.size())return fail(error,"cannot buffer XML");
    LARGE_INTEGER zero{};
    if(FAILED(stream->Seek(zero,STREAM_SEEK_SET,nullptr))
        ||FAILED(CreateXmlReader(__uuidof(IXmlReader),reinterpret_cast<void**>(reader.GetAddressOf()),nullptr))
        ||FAILED(reader->SetProperty(XmlReaderProperty_DtdProcessing,DtdProcessing_Prohibit))
        ||FAILED(reader->SetProperty(XmlReaderProperty_XmlResolver,0))
        ||FAILED(reader->SetProperty(XmlReaderProperty_MaxElementDepth,4))
        ||FAILED(reader->SetInput(stream.Get())))return fail(error,"cannot initialize XML reader");
    Builder builder(level);
    XmlNodeType type=XmlNodeType_None; HRESULT hr;
    while((hr=reader->Read(&type))==S_OK) {
        UINT depth=0; const wchar_t *name=nullptr,*uri=nullptr; UINT length=0,u=0;
        if(FAILED(reader->GetDepth(&depth)))return fail(error,"cannot read XML depth");
        if(type==XmlNodeType_EndElement&&depth)--depth;
        if(type==XmlNodeType_Element||type==XmlNodeType_EndElement) {
            if(FAILED(reader->GetLocalName(&name,&length))||FAILED(reader->GetNamespaceUri(&uri,&u))||u)return fail(error,"XML namespaces are unsupported");
        }
        std::wstring tag=name?std::wstring(name,length):L"";
        if(type==XmlNodeType_Element) {
            bool empty=reader->IsEmptyElement()!=FALSE; Attributes a;
            if(!attributes(reader.Get(),a))return fail(error,"invalid XML attributes");
            if(!builder.element(static_cast<int>(depth),tag,std::move(a),empty,error))return false;
        } else if(type==XmlNodeType_EndElement) {
            if(!builder.endElement(static_cast<int>(depth),tag,error))return false;
        } else if(type==XmlNodeType_Text||type==XmlNodeType_CDATA) {
            const wchar_t* value=nullptr; UINT size=0;
            if(FAILED(reader->GetValue(&value,&size)))return fail(error,"cannot read XML text");
            for(UINT i=0;i<size;++i)if(value[i]!=L' '&&value[i]!=L'\t'&&value[i]!=L'\r'&&value[i]!=L'\n')return fail(error,"path elements do not accept text");
        } else if(type==XmlNodeType_DocumentType)return fail(error,"DOCTYPE is prohibited");
    }
    if(FAILED(hr)) {
        UINT line=0,column=0;reader->GetLineNumber(&line);reader->GetLinePosition(&column);
        error="invalid XML at line "+std::to_string(line)+", column "+std::to_string(column);return false;
    }
    return builder.finish(out,error);
}
}
