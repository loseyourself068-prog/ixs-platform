#include "ixs/loader.hpp"
#include "ixs/checked_math.hpp"
namespace ixs {
Result<LoadPlan> create_load_plan(const Image& image) {
    LoadPlan plan; plan.architecture=image.header.architecture;
    plan.entry=image.header.entry; plan.image_base=image.header.image_base;
    plan.position_independent=(image.header.flags&bits(ImageFlag::PIE))!=0;
    plan.system_application=(image.header.flags&bits(ImageFlag::SYSTEM_APP))!=0;
    for(const auto& s:image.sections) {
        auto end=checked_add(s.virtual_address,s.memory_size);
        if(!end) return end.error();
        if(s.memory_size==0) continue;
        plan.segments.push_back(SegmentPlan{s.name,s.file_offset,s.file_size,
            s.virtual_address,s.memory_size,s.flags});
    }
    if(plan.segments.empty())
        return make_error(ErrorCode::InvalidHeader,"No loadable segments");
    return plan;
}
}
