#include "ixs/widget_runtime.hpp"
#include "ixs/security.hpp"
#include "ixs/checked_math.hpp"
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <set>
#include <cstring>
#include <limits>

namespace ixs::widget {
EventQueue::EventQueue(std::size_t capacity):capacity_(std::max<std::size_t>(1,capacity)){}
Result<void> EventQueue::push(Event e){if(queue_.size()>=capacity_)return make_error(ErrorCode::PolicyDenied,"Widget event queue is full");queue_.push_back(e);return {};}
bool EventQueue::pop(Event& e){if(queue_.empty())return false;e=queue_.front();queue_.pop_front();return true;}
std::size_t EventQueue::size()const noexcept{return queue_.size();}
Canvas::Canvas(std::uint32_t w,std::uint32_t h,std::size_t max_pixels):width_(w),height_(h){
    if(w==0||h==0||static_cast<std::uint64_t>(w)*h>max_pixels||static_cast<std::uint64_t>(w)*h>std::numeric_limits<std::size_t>::max()/4){width_=height_=0;return;}
    pixels_.resize(static_cast<std::size_t>(w)*h*4);
}
void Canvas::pixel(std::int32_t x,std::int32_t y,Color c)noexcept{if(x<0||y<0||static_cast<std::uint32_t>(x)>=width_||static_cast<std::uint32_t>(y)>=height_)return;const auto p=(static_cast<std::size_t>(y)*width_+static_cast<std::size_t>(x))*4;pixels_[p]=std::byte(c.r);pixels_[p+1]=std::byte(c.g);pixels_[p+2]=std::byte(c.b);pixels_[p+3]=std::byte(c.a);}
Result<void> Canvas::clear(Color c){if(pixels_.empty())return make_error(ErrorCode::InvalidArgument,"Canvas dimensions are invalid or exceed the pixel budget");for(std::size_t i=0;i<pixels_.size();i+=4){pixels_[i]=std::byte(c.r);pixels_[i+1]=std::byte(c.g);pixels_[i+2]=std::byte(c.b);pixels_[i+3]=std::byte(c.a);}return {};}
Result<void> Canvas::fill(Rect r,Color c){if(pixels_.empty()||r.width<0||r.height<0)return make_error(ErrorCode::InvalidArgument,"Invalid canvas or rectangle");const auto x0=std::max<std::int64_t>(0,r.x),y0=std::max<std::int64_t>(0,r.y);const auto x1=std::min<std::int64_t>(width_,static_cast<std::int64_t>(r.x)+r.width),y1=std::min<std::int64_t>(height_,static_cast<std::int64_t>(r.y)+r.height);for(auto y=y0;y<y1;++y)for(auto x=x0;x<x1;++x)pixel(static_cast<std::int32_t>(x),static_cast<std::int32_t>(y),c);return {};}
Result<void> Canvas::outline(Rect r,Color c){if(r.width<0||r.height<0)return make_error(ErrorCode::InvalidArgument,"Negative rectangle size");if(r.width==0||r.height==0)return {};const auto x2=static_cast<std::int64_t>(r.x)+r.width-1,y2=static_cast<std::int64_t>(r.y)+r.height-1;if(x2>INT32_MAX||y2>INT32_MAX)return make_error(ErrorCode::InvalidArgument,"Rectangle endpoint overflows signed coordinates");auto a=line(r.x,r.y,static_cast<std::int32_t>(x2),r.y,c);if(!a)return a;auto b=line(r.x,r.y,r.x,static_cast<std::int32_t>(y2),c);if(!b)return b;auto d=line(static_cast<std::int32_t>(x2),r.y,static_cast<std::int32_t>(x2),static_cast<std::int32_t>(y2),c);if(!d)return d;return line(r.x,static_cast<std::int32_t>(y2),static_cast<std::int32_t>(x2),static_cast<std::int32_t>(y2),c);}
Result<void> Canvas::line(std::int32_t x0,std::int32_t y0,std::int32_t x1,std::int32_t y1,Color c){if(pixels_.empty())return make_error(ErrorCode::InvalidArgument,"Invalid canvas");std::int64_t x=x0,y=y0,dx=std::llabs(static_cast<std::int64_t>(x1)-x0),dy=std::llabs(static_cast<std::int64_t>(y1)-y0),sx=x0<x1?1:-1,sy=y0<y1?1:-1,err=dx-dy;const auto max_steps=static_cast<std::uint64_t>(width_)+height_+4096U;if(static_cast<std::uint64_t>(dx+dy+1)>max_steps)return make_error(ErrorCode::InvalidArgument,"Line exceeds the bounded rasterization limit");for(std::uint64_t n=0;n<static_cast<std::uint64_t>(dx+dy+1);++n){pixel(static_cast<std::int32_t>(x),static_cast<std::int32_t>(y),c);if(x==x1&&y==y1)break;const auto e2=2*err;if(e2>-dy){err-=dy;x+=sx;}if(e2<dx){err+=dx;y+=sy;}}return {};}
std::span<const std::byte> Canvas::pixels()const noexcept{return pixels_;}std::uint32_t Canvas::width()const noexcept{return width_;}std::uint32_t Canvas::height()const noexcept{return height_;}
Result<void> validate_tree(const std::vector<Node>& nodes,std::size_t max_nodes){
    if(nodes.size()>max_nodes)return make_error(ErrorCode::PolicyDenied,"Widget node limit exceeded");
    std::set<std::uint32_t> ids;
    for(const auto& n:nodes){
        if(n.id==0||!ids.insert(n.id).second)return make_error(ErrorCode::InvalidArgument,"Widget node IDs must be nonzero and unique");
        if(n.bounds.width<0||n.bounds.height<0||n.role.empty()||n.role.size()>64)return make_error(ErrorCode::InvalidArgument,"Widget node has invalid geometry or role");
        if(n.label.size()>4096)return make_error(ErrorCode::InvalidArgument,"Widget accessibility label too long");
        const auto right=static_cast<std::int64_t>(n.bounds.x)+n.bounds.width;
        const auto bottom=static_cast<std::int64_t>(n.bounds.y)+n.bounds.height;
        if(right>INT32_MAX||right<INT32_MIN||bottom>INT32_MAX||bottom<INT32_MIN)
            return make_error(ErrorCode::InvalidArgument,"Widget node geometry overflows coordinate range");
    }
    return {};
}

std::optional<std::uint32_t> hit_test(const std::vector<Node>& nodes,
                                      std::int32_t x,std::int32_t y){
    for(auto it=nodes.rbegin();it!=nodes.rend();++it){
        const auto& b=it->bounds;
        if(b.width==0||b.height==0)continue;
        const auto right=static_cast<std::int64_t>(b.x)+b.width;
        const auto bottom=static_cast<std::int64_t>(b.y)+b.height;
        if(x>=b.x&&y>=b.y&&static_cast<std::int64_t>(x)<right&&
           static_cast<std::int64_t>(y)<bottom)return it->id;
    }
    return std::nullopt;
}

std::vector<std::uint32_t> focus_order(const std::vector<Node>& nodes){
    std::vector<std::uint32_t> result;
    result.reserve(nodes.size());
    for(const auto& node:nodes)if(node.focusable)result.push_back(node.id);
    return result;
}

std::optional<std::uint32_t> next_focus(const std::vector<Node>& nodes,
                                        std::uint32_t current,int direction){
    if(direction!=1&&direction!=-1)return std::nullopt;
    const auto order=focus_order(nodes);
    if(order.empty())return std::nullopt;
    const auto it=std::find(order.begin(),order.end(),current);
    if(it==order.end())return direction>0?std::optional<std::uint32_t>(order.front()):
                                          std::optional<std::uint32_t>(order.back());
    const auto index=static_cast<std::size_t>(std::distance(order.begin(),it));
    if(direction>0)return order[(index+1)%order.size()];
    return order[(index+order.size()-1)%order.size()];
}


Result<std::vector<Rect>> distribute(Rect bounds,std::span<const LayoutItem> items,
                                     Axis axis,std::int32_t gap){
    if(bounds.width<0||bounds.height<0||gap<0)
        return make_error(ErrorCode::InvalidArgument,"Layout bounds and gap must be non-negative");
    if(items.empty())return std::vector<Rect>{};
    std::uint64_t total_weight=0;
    for(const auto& item:items){
        if(item.id==0||item.weight==0)
            return make_error(ErrorCode::InvalidArgument,"Layout item IDs and weights must be non-zero");
        auto sum=checked_add(total_weight,item.weight);if(!sum)return sum.error();
        total_weight=sum.value();
    }
    const std::int64_t main_size=axis==Axis::Horizontal?bounds.width:bounds.height;
    auto gap_total=checked_mul(static_cast<std::uint64_t>(gap),
                               static_cast<std::uint64_t>(items.size()-1));
    if(!gap_total)return gap_total.error();
    if(gap_total.value()>static_cast<std::uint64_t>(main_size))
        return make_error(ErrorCode::InvalidArgument,"Layout gaps exceed available space");
    const auto gaps=static_cast<std::int64_t>(gap_total.value());
    const auto available=static_cast<std::uint64_t>(main_size-gaps);
    std::vector<Rect> output;output.reserve(items.size());
    std::int64_t cursor=axis==Axis::Horizontal?bounds.x:bounds.y;
    std::uint64_t distributed=0;
    for(std::size_t i=0;i<items.size();++i){
        std::uint64_t extent;
        if(i+1==items.size())extent=available-distributed;
        else {
            auto product=checked_mul(available,items[i].weight);if(!product)return product.error();
            extent=product.value()/total_weight;
        }
        if(extent>static_cast<std::uint64_t>(INT32_MAX))
            return make_error(ErrorCode::IntegerOverflow,"Layout child extent exceeds coordinate range");
        Rect child;
        if(axis==Axis::Horizontal){child={static_cast<std::int32_t>(cursor),bounds.y,static_cast<std::int32_t>(extent),bounds.height};}
        else {child={bounds.x,static_cast<std::int32_t>(cursor),bounds.width,static_cast<std::int32_t>(extent)};}
        output.push_back(child);
        distributed+=extent;
        cursor+=static_cast<std::int64_t>(extent)+gap;
        if(cursor>INT32_MAX||cursor<INT32_MIN)
            return make_error(ErrorCode::IntegerOverflow,"Layout position exceeds coordinate range");
    }
    return output;
}

Storage::Storage(std::size_t quota_bytes):quota_(quota_bytes){}
Result<void> Storage::set(std::string key,std::vector<std::byte> value){
    if(key.empty()||key.size()>256||key.find('\0')!=std::string::npos)
        return make_error(ErrorCode::InvalidArgument,"Storage key is invalid");
    auto found=values_.find(key);
    const std::size_t old_cost=found==values_.end()?0:key.size()+found->second.size();
    if(key.size()>quota_||value.size()>quota_-key.size())
        return make_error(ErrorCode::PolicyDenied,"Storage item exceeds quota");
    const std::size_t new_cost=key.size()+value.size();
    if(used_-old_cost>quota_-new_cost)
        return make_error(ErrorCode::PolicyDenied,"Widget storage quota exceeded");
    used_=used_-old_cost+new_cost;
    values_[std::move(key)]=std::move(value);
    return {};
}
std::optional<std::span<const std::byte>> Storage::get(const std::string& key)const{
    auto it=values_.find(key);if(it==values_.end())return std::nullopt;
    return std::span<const std::byte>(it->second);
}
bool Storage::erase(const std::string& key){
    auto it=values_.find(key);if(it==values_.end())return false;
    used_-=key.size()+it->second.size();values_.erase(it);return true;
}
void Storage::clear()noexcept{values_.clear();used_=0;}
std::size_t Storage::used()const noexcept{return used_;}
std::size_t Storage::quota()const noexcept{return quota_;}
std::size_t Storage::size()const noexcept{return values_.size();}

namespace {
void put_u16(std::vector<std::byte>& out,std::uint16_t value){out.push_back(std::byte(value&0xffU));out.push_back(std::byte((value>>8U)&0xffU));}
void put_u32(std::vector<std::byte>& out,std::uint32_t value){for(unsigned i=0;i<4;++i)out.push_back(std::byte((value>>(i*8U))&0xffU));}
std::uint16_t get_u16(std::span<const std::byte> b,std::size_t p){return static_cast<std::uint16_t>(std::to_integer<unsigned>(b[p])|(std::to_integer<unsigned>(b[p+1])<<8U));}
std::uint32_t get_u32(std::span<const std::byte> b,std::size_t p){std::uint32_t v=0;for(unsigned i=0;i<4;++i)v|=std::to_integer<std::uint32_t>(b[p+i])<<(i*8U);return v;}
}
Result<void> ResourceBundle::add(std::string name,std::vector<std::byte> bytes){
    if(name.empty()||name.size()>255||name.find_first_of("\\/\r\n")!=std::string::npos||name=="."||name=="..")
        return make_error(ErrorCode::InvalidArgument,"Resource name is invalid");
    if(resources_.contains(name))return make_error(ErrorCode::InvalidArgument,"Duplicate resource name");
    resources_.emplace(std::move(name),std::move(bytes));return {};
}
bool ResourceBundle::erase(const std::string& name){return resources_.erase(name)!=0;}
std::optional<std::span<const std::byte>> ResourceBundle::find(const std::string& name)const{
    auto it=resources_.find(name);if(it==resources_.end())return std::nullopt;
    return std::span<const std::byte>(it->second);
}
std::size_t ResourceBundle::size()const noexcept{return resources_.size();}
Result<std::vector<std::byte>> ResourceBundle::serialize(std::size_t maximum_size)const{
    if(resources_.size()>65535)return make_error(ErrorCode::PolicyDenied,"Too many resources in bundle");
    std::vector<std::byte> out{std::byte{'I'},std::byte{'W'},std::byte{'R'},std::byte{1}};
    put_u32(out,static_cast<std::uint32_t>(resources_.size()));
    for(const auto& [name,data]:resources_){
        if(name.empty()||name.size()>255||data.size()>UINT32_MAX)
            return make_error(ErrorCode::InvalidArgument,"Resource entry exceeds format limits");
        const auto needed=2U+4U+name.size()+data.size()+4U;
        if(out.size()>maximum_size||needed>maximum_size-out.size())
            return make_error(ErrorCode::PolicyDenied,"Resource bundle exceeds size limit");
        put_u16(out,static_cast<std::uint16_t>(name.size()));
        put_u32(out,static_cast<std::uint32_t>(data.size()));
        for(char character:name)out.push_back(static_cast<std::byte>(static_cast<unsigned char>(character)));
        out.insert(out.end(),data.begin(),data.end());
    }
    if(out.size()+4U>maximum_size)return make_error(ErrorCode::PolicyDenied,"Resource bundle exceeds size limit");
    put_u32(out,crc32(out));
    return out;
}
Result<ResourceBundle> ResourceBundle::parse(std::span<const std::byte> bytes,std::size_t maximum_size){
    if(bytes.size()>maximum_size||bytes.size()<12)
        return make_error(ErrorCode::InvalidRange,"Resource bundle size is invalid");
    if(bytes[0]!=std::byte{'I'}||bytes[1]!=std::byte{'W'}||bytes[2]!=std::byte{'R'}||bytes[3]!=std::byte{1})
        return make_error(ErrorCode::BadMagic,"Resource bundle magic is invalid");
    const auto stored_crc=get_u32(bytes,bytes.size()-4);
    if(crc32(bytes.first(bytes.size()-4))!=stored_crc)
        return make_error(ErrorCode::ChecksumMismatch,"Resource bundle CRC32 mismatch");
    const auto count=get_u32(bytes,4);
    if(count>65535)return make_error(ErrorCode::PolicyDenied,"Resource count exceeds limit");
    ResourceBundle bundle;std::size_t cursor=8;const auto limit=bytes.size()-4;
    for(std::uint32_t i=0;i<count;++i){
        if(cursor>limit||limit-cursor<6)return make_error(ErrorCode::Truncated,"Resource record header is truncated");
        const auto name_size=get_u16(bytes,cursor);const auto data_size=get_u32(bytes,cursor+2);cursor+=6;
        if(name_size==0||name_size>255||name_size>limit-cursor)
            return make_error(ErrorCode::InvalidRange,"Resource name range is invalid");
        std::string name;name.reserve(name_size);
        for(std::size_t j=0;j<name_size;++j)name.push_back(static_cast<char>(std::to_integer<unsigned char>(bytes[cursor+j])));
        cursor+=name_size;
        if(data_size>limit-cursor)return make_error(ErrorCode::InvalidRange,"Resource payload range is invalid");
        std::vector<std::byte> payload(bytes.begin()+static_cast<std::ptrdiff_t>(cursor),bytes.begin()+static_cast<std::ptrdiff_t>(cursor+data_size));
        cursor+=data_size;
        auto added=bundle.add(std::move(name),std::move(payload));if(!added)return added.error();
    }
    if(cursor!=limit)return make_error(ErrorCode::InvalidRange,"Trailing bytes in resource bundle");
    return bundle;
}

}
