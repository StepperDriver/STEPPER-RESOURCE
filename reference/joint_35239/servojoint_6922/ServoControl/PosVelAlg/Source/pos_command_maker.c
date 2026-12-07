#include "pos_command_maker.h"
#include "std_servolib.h"

int16_t pcmd_maker(struct pcmd_maker *m_pmaker,int64_t *pcmd_in,int32_t *m_dpcmd)
{
    int64_t lltmp;
    int64_t px64;
    int64_t pex64;
    int32_t pex;
    //get the error of position command
    m_pmaker->var.pcmd_err = *pcmd_in - m_pmaker->var.pcmd_out;
    //这里是不是要放大脉冲误差，这里放大是因为加速度，减速度等系数需要进行放大，保证精度
    //所以脉冲误差数也需要进行放大，从而达到一样的精度
    
    //如果剩余的脉冲不够一个减速周期,收束条件
    if(m_pmaker->var.pcmd_err <= m_pmaker->param.vpdec)
    {
        //用剩余的位置减去上一周期输出的位置指令，看看之间的差值是否大于减加速度
        lltmp = m_pmaker->var.pcmd_err - m_pmaker->var.vpx;
        if((lltmp > -m_pmaker->param.vpdec) && (lltmp < m_pmaker->param.vpdec) )
        {
            m_pmaker->var.vpx = m_pmaker->var.pcmd_err;
            m_pmaker->var.endf = ((m_pmaker->var.pcmd_err == 0) ? SERVO_TRUE : SERVO_FALSE);
            
            //这里要跳出循环，表示完成本次位置规划，可能要在最外层加入一个do while循环
        }
        //如果减速度太大，可能还需要退出继续下面的执行
    }

    //速度检查，避免速度超过最大速度+减加速度
    m_pmaker->var.endf = SERVO_FALSE;
    //获取上次输出的脉冲速度绝对值
    m_pmaker->var.avp  = QABS(m_pmaker->var.vpx);
    if(m_pmaker->var.avp > (m_pmaker->param.maxvp + m_pmaker->param.vpdec))
    {
        if(m_pmaker->var.vpx > 0)
        {
            m_pmaker->var.vpx = m_pmaker->var.vpx - m_pmaker->param.vpdec;
        }
        else
        {
            m_pmaker->var.vpx = m_pmaker->var.vpx + m_pmaker->param.vpdec;
        }
        //这里应该直接结束本次规划计算
    }

    //到减速停止(零速)为止的位置指令脉冲量的运算
    //计算从当前速度减速到0速需要的总脉冲量
    m_pmaker->var.n = m_pmaker->var.avp / m_pmaker->param.vpdec;
    m_pmaker->var.rem = m_pmaker->var.avp - m_pmaker->var.n * m_pmaker->param.vpdec;
    //奇数偶数判定
    //0.5*V*t
    if(m_pmaker->var.n && 0x0001)
    {
        //奇数
        px64 = ((m_pmaker->var.n + 1) >> 1) * (m_pmaker->var.avp + m_pmaker->var.rem);
    }
    else
    {
        //偶数
        px64 = (m_pmaker->var.n + 1)* ((m_pmaker->var.avp + m_pmaker->var.rem) >> 1);
    }

    //区域检查，减速到停止时的位置指令偏差运算
    if(m_pmaker->var.vpx >= 0 && m_pmaker->var.pcmd_err > 0)//脉冲频率为正数，剩余的位置的也大于0
    {
        //当上一次输出脉冲频率为正，
        //并且位置误差（还没有走的脉冲数）也是正值且不等于0
        pex64 = m_pmaker->var.pcmd_err - px64;
        //计算目前没走的脉冲和减速需要的脉冲之间的差值
        if((pex64 <= 0x7FFFFFFF) && (pex64 >= (-0x80000000)))
        {
            //这里要求位置剩余还有32位数,直接赋值给pex
            pex = (int32_t)pex64;
            //继续向下运行
        }
        else if (pex64 > 0x7FFFFFFF)
        {
            //超过32bit（正数）正向加速
            m_pmaker->var.vpx = m_pmaker->var.vpx + m_pmaker->param.vpacc;
            if(m_pmaker->var.vpx > m_pmaker->param.maxvp)
            {
                m_pmaker->var.vpx = m_pmaker->param.maxvp;
            }
            //结束
        }
        else
        {
            //同理（负数）直接减速
            m_pmaker->var.vpx = m_pmaker->var.vpx - m_pmaker->param.vpdec;
            if(m_pmaker->var.vpx < -m_pmaker->param.maxvp)
            {
                m_pmaker->var.vpx = -m_pmaker->param.maxvp;
            }
            //结束
        }
    }
    else if ( (m_pmaker->var.vpx <= 0) && (m_pmaker->var.pcmd_err < 0)) 
    {
        //同样也是在剩余的脉冲数中去除减速需要的脉冲数
        pex64 = m_pmaker->var.pcmd_err + px64;
        if((pex64 <= 0x7FFFFFFF) && (pex64 >= (-0x80000000)))
        {
            //直接给定pex，后续进行处理
            if(pex64 == (-0x80000000))
            {
                pex = 0x7FFFFFFF;
            }
            else
            {
                pex = (int32_t)-pex64;
            }
            
        }
        else if (pex64 > 0x7FFFFFFF)
        {
            //超过32bit（正数）反向减速
            m_pmaker->var.vpx = m_pmaker->var.vpx + m_pmaker->param.vpdec;
            if(m_pmaker->var.vpx > m_pmaker->param.maxvp)
            {
                m_pmaker->var.vpx = m_pmaker->param.maxvp;
            }
            //结束
        }
        else
        {
            //超过32bit（负数）反向加速
            m_pmaker->var.vpx = m_pmaker->var.vpx - m_pmaker->param.vpacc;
            if(m_pmaker->var.vpx < -m_pmaker->param.maxvp)
            {
                m_pmaker->var.vpx = -m_pmaker->param.maxvp;
            }
            //结束
        }
    }
    else if (m_pmaker->var.vpx < 0 && m_pmaker->var.pcmd_err >= 0)
    {
        m_pmaker->var.vpx = m_pmaker->var.vpx +  m_pmaker->param.vpdec;
        if(m_pmaker->var.vpx > m_pmaker->param.maxvp)
        {
            m_pmaker->var.vpx = m_pmaker->param.maxvp;
        }
    }
    else
    {
        m_pmaker->var.vpx = m_pmaker->var.vpx -  m_pmaker->param.vpdec;
        if(m_pmaker->var.vpx < -m_pmaker->param.maxvp)
        {
            m_pmaker->var.vpx = -m_pmaker->param.maxvp;
        }   
    }
    //加速
    if(pex > m_pmaker->var.n)
    {

    }
    //减速
    else if (pex < 0)
    {
        if(pex <= -m_pmaker->var.avp)
        {

        }
        else if (pex <= -(m_pmaker->var.n + 1)*m_pmaker->var.rem)
        {
            
        }
        else
        {
            
        }
        
    }    




}