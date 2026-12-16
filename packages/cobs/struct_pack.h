#ifndef __STRUCT_PACK_H
#define __STRUCT_PACK_H

#ifdef __cplusplus
extern "C" {
#endif

#include <rtthread.h>

rt_inline rt_uint8_t unpack_uint8(rt_uint8_t **ptr)
{
    rt_uint8_t ret;
    rt_uint8_t *ret_ptr = (rt_uint8_t *)&ret;

    ret_ptr[0] = *(*ptr)++;
    return ret;
}

rt_inline rt_int8_t unpack_int8(rt_uint8_t **ptr)
{
    rt_int8_t ret;
    rt_uint8_t *ret_ptr = (rt_uint8_t *)&ret;

    ret_ptr[0] = *(*ptr)++;
    return ret;
}

rt_inline rt_uint16_t unpack_uint16(rt_uint8_t **ptr)
{
    rt_uint16_t ret;
    rt_uint8_t *ret_ptr = (rt_uint8_t *)&ret;

    ret_ptr[0] = *(*ptr)++;
    ret_ptr[1] = *(*ptr)++;
    return ret;
}

rt_inline rt_int16_t unpack_int16(rt_uint8_t **ptr)
{
    rt_int16_t ret;
    rt_uint8_t *ret_ptr = (rt_uint8_t *)&ret;

    ret_ptr[0] = *(*ptr)++;
    ret_ptr[1] = *(*ptr)++;
    return ret;
}

rt_inline rt_uint32_t unpack_uint32(rt_uint8_t **ptr)
{
    rt_uint32_t ret;
    rt_uint8_t *ret_ptr = (rt_uint8_t *)&ret;

    ret_ptr[0] = *(*ptr)++;
    ret_ptr[1] = *(*ptr)++;
    ret_ptr[2] = *(*ptr)++;
    ret_ptr[3] = *(*ptr)++;
    return ret;
}


rt_inline rt_int32_t unpack_int32(rt_uint8_t **ptr)
{
    rt_int32_t ret;
    rt_uint8_t *ret_ptr = (rt_uint8_t *)&ret;

    ret_ptr[0] = *(*ptr)++;
    ret_ptr[1] = *(*ptr)++;
    ret_ptr[2] = *(*ptr)++;
    ret_ptr[3] = *(*ptr)++;
    return ret;
}


rt_inline float unpack_float(rt_uint8_t **ptr)
{
    float ret;
    rt_uint8_t *ret_ptr = (rt_uint8_t *)&ret;

    ret_ptr[0] = *(*ptr)++;
    ret_ptr[1] = *(*ptr)++;
    ret_ptr[2] = *(*ptr)++;
    ret_ptr[3] = *(*ptr)++;
    return ret;
}

rt_inline void pack_int8(rt_uint8_t **ptr, rt_int8_t value)
{
    rt_uint8_t *value_ptr = (rt_uint8_t *)&value;

    *(*ptr)++ = value_ptr[0];
}

rt_inline void pack_uint16(rt_uint8_t **ptr, rt_uint16_t value)
{
    rt_uint8_t *value_ptr = (rt_uint8_t *)&value;

    *(*ptr)++ = value_ptr[0];
    *(*ptr)++ = value_ptr[1];
}

rt_inline void pack_int16(rt_uint8_t **ptr, rt_int16_t value)
{
    rt_uint8_t *value_ptr = (rt_uint8_t *)&value;

    *(*ptr)++ = value_ptr[0];
    *(*ptr)++ = value_ptr[1];
}

rt_inline void pack_uint32(rt_uint8_t **ptr, rt_uint32_t value)
{
    rt_uint8_t *value_ptr = (rt_uint8_t *)&value;

    *(*ptr)++ = value_ptr[0];
    *(*ptr)++ = value_ptr[1];
    *(*ptr)++ = value_ptr[2];
    *(*ptr)++ = value_ptr[3];
}

rt_inline void pack_int32(rt_uint8_t **ptr, rt_int32_t value)
{
    rt_uint8_t *value_ptr = (rt_uint8_t *)&value;

    *(*ptr)++ = value_ptr[0];
    *(*ptr)++ = value_ptr[1];
    *(*ptr)++ = value_ptr[2];
    *(*ptr)++ = value_ptr[3];
}

rt_inline void pack_float(rt_uint8_t **ptr, float value)
{
    rt_uint8_t *value_ptr = (rt_uint8_t *)&value;

    *(*ptr)++ = value_ptr[0];
    *(*ptr)++ = value_ptr[1];
    *(*ptr)++ = value_ptr[2];
    *(*ptr)++ = value_ptr[3];
}


#ifdef __cplusplus
}
#endif

#endif /* __STRUCT_PACK_H */

/*****END OF FILE****/
