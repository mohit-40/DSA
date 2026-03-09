## 1. 
CN <---> GNB <---> UE

PROTOCOL: 
*   PHY   
*   MAC 
*   RLC 
*   PDCP 
* RRC   SDAP 
* NAS


## 2. 
OSI MODEL 
1.	Physical
2.	Data Link 
3.	Network (RRC NAS)
4.	Transport (TCP UDP SCTP) 

## 3
* CP UP 
* L1 L2 L3 
* CU DU

<pre>
   PHY (DU)  
   MAC 
   RLC
 
   PDCP (CU)
RRC  SDAP 
NAS
</pre>

## 3. EACH PROTOCOL SIGNIFICANCE 
<pre>
* PHY	    Transmission over air
* MAC	    Scheduling
* RLC  	    Reliability + Segmentation
* PDCP	    Security + Header compression
* RRC       Radio connection control
* NAS       Core Network ↔ UE signaling
* SDAP      QoS handling for User Plane
</pre>


* PHY:
   convert bits -> radio signal and transmit the signal over the air 

* MAC:  
   Controls how multiple UEs share radio resources.
   1. Resource Scheduling
   2. Random Access Control
   3. HARQ Management 
   4. Logical Channel Prioritization: if buffer has the SRB and DRB data the MAC decide the priority.
   5. Multiplexing
   6. Buffer Status & Power Control
* RLC:
   1. Segmentation & Reassembly : Segments large PDCP SDUs into smaller RLC PDUs. Reassembles them at receiver. 
   2. Reliable Delivery: lost radio packet are retransmitted. (AM/UM/TM)
   3. In-Sequence Delivery: PDCP receives data in sequence. 
   4. Duplicate Detection: RLC discards duplicates using sequence numbers.
   5. Flow Control : Controls how much data is sent. 
* PDCP: 
   1. Ciphering / integrity of RRC,NAS msg and user plane data. 
      * user plane data is ciphered but not integrity procted by default because it will adds latency and processing overhead
   2. Header compression 
* SDAP:  
   Maps QoS Flow ↔ DRB.
* RRC:  
   RRC is a decision layer

   1. Controls lifecycle of the radio connection between the GNB and UE:
   2. RRC decide and manages: 
        * RRC setup
        * RRC Release
        * RRC Reconfiguration
        * RRC Reestablishment
        * Handover
   3. RRC decide measurement configuration  
   4. RRC configure SRB, DRB, QOS Flow grouping. 
   5. RRC decide the SIB information.
   6. RRC configure security activation for rrc msg. 
   7. RRC configure lower layer paramter: 
        * MAC parameters
        * PDCP parameters 
        * RLC mode (AM/UM)

* NAS: CN-UE 
   * Registration Request
   * Authentication Request
   * Security Mode Command
   * Registration Accept

# 4. RADIO FRAME STRUCTURE 
Radio Frame in 5G: The Foundation of 5G  
Everything (system info, control signals, user data) over the air is transmitted in radio frames,
and what goes into those frames is determined by physical channels like PBCH, PRACH, PDCCH, PDSCH, PUCCH , PUSCH, etc.   
🔹 PDCCH → tells you about PDSCH  
🔹 PDSCH → carries the actual message/data

A radio frame is time-frequency grid where the OFDM symbols are arranged in time and subcarriers are arranged in frequency.  
📌 10 ms Radio frame => 10 sub frame (1ms each) => 2^μ slot each => 12/14 ofdm symbol (cyclic or extended cyclic)  
Number of subcarriers (frequency) depends on channel bandwidth and SCS.  

<pre>
Time →  
┌────┬────┬────┬────┐  
│Sym1│Sym2│Sym3│Sym4│ Freq  
├────┼────┼────┼────┤  ↓  
│    │    │    │    │ ← Subcarrier 1  
├────┼────┼────┼────┤  
│    │    │    │    │ ← Subcarrier 2  
├────┼────┼────┼────┤  
│    │    │    │    │ ← Subcarrier 3  
</pre>

- ### Numerology
Numerology (μ) is an index that determines:
1. Subcarrier spacing (Δf)
2. Slot duration(T)

Increasing μ => larger subcarrier spacing => decrease slot duration => Faster Scheduling in a time interval 

1 Subframe = 2^μ slot  
Subcarrier spacing = 15*(2^u) = 1 / T   

Not every numerology can be used for every physical channel and signals to balance coverage, latency, synchronization robustness, and UE complexity.   
As per 3gpp:  
μ	Subcarrier Spacing  
0	15 kHz  
1	30 kHz  
2	60 kHz  
3	120 kHz  
4	240 kHz  

- ### 
Subcarrier: we divide bandwidth into small freq component, each freq component is one subcarrier.   
OFDM symbol : OFDM symbol carries modulated data arcoss multiple orthogonal subcarrier simultaneously  

Subcarriers are orthogonal because their spacing is chosen as the reciprocal of the symbol duration.   
orthogonality condition for complex exponential waveform : SCS (Δf) = 1/symbol duration(T) =>  f2 = f1 + 1/T =>  ∫sc1 . sc2. dt = 0   

Modulation:   
`   bits data = 10 11 01  `
   We will transmit the data in different subcarrier at t1 instead of in same subcarrier at t1-t3.  
   QAM mapping: we assign the amplitude for each bits pattern like 10 = a1, 11 = a2, 01 = a3   
   subcarrier signal:   
      Suppose we follow the cos waveform.   
      sc1 = a1. cos(f1t)  
      sc2 = a2. cos(f2t)   
      sc3 = a3. cos(f3t)   
   transmitted signal r(t) = Sum of all subcarriers signal = sc1 + sc2 + sc3   
Demodulation:   
   SCS (Δf) = 1/symbol duration(T) =>  f2 = f1 + 1/T =>  ∫ sc1 . sc2. dt = 0   
   ∫ sc1 . (sc1+sc2+sc3) = a1. T/2  
   a1 = ​2/T . ∫r(t). sc1​. dt ​  

QAM:   
In 5G NR, modulation can be: QPSK, 16QAM, 64QAM, 256QAM   
Each subcarrier carries:  
2 bits (QPSK)   
4 bits (16QAM)  
6 bits (64QAM)  
8 bits (256QAM)  
 
So if you have 100 subcarriers and 256QAM:  
100×8=800 bits per OFDM symbol  
so higher the QAM, higher the speed   


Cyclic and Extended cyclic prefix :   
   it is to add guard time in beginning of  OFDM symbol   
   the last part of an OFDM symbol is copy and is appended to the beginning of the symbol.  
   Preserves orthogonality, prevent Inter-Symbol Interference, multipath effects.  
Cyclic prefix : short duration  
Extended Cyclic prefix : longer duration  

4G vs 5G   
LTE has Single Numerology (u=1, SCS = 15khz, slot = 1 each) vs 5G has multiple numerology   
5G introduces mmWave freq bands with very large bandwidth, enabling extremely high throughput but less coverage.  
no concept of BWP in 4g   

- ## 6. 
Smallest time-freq unit = Resource Element (RE) = 1 subcarrier x 1 OFDM symbol.  
1 PRB/CRB = 1 RB = 12 subcarriers x 1 slot (14 OFDM symbols)   
RB is allocated to a UE   
num RB = (BW/SCS)/12 = BW/(SCS*12)  

CRB(relative to point A) / PRB(relative to BWP)  

7.   
SFN = System Frame Number = 1024   
SFN is a 10-bit number → it goes from 0 to 1023.  
That means the SFN counter repeats every 10.24 seconds.  

ARFCN  = ARFCN is just a number that uniquely identifies a carrier frequency.  
{  
   easy to scan : ARFCN gives a finite, integer set of candidates, instead of scanning a continuous MHz range.  
   easy to encode   
   is integer, non decimal and no unit  
   GSCN allows the UE to compute the absolute frequency of an SSB directly.  
}  
  
8. Slot Format    
each symbol in slot can be used for dl or ul or f   
therioticall 3^14 slot format are possible but 3GPP allows only 61 predefined symbol combination because only practical patterns are useful
  
for a UE, each slot can have a different slot format, especially in dynamic TDD.
  
TDD = DL/UL happen same freq   
FDD = DL/UL happen same time 
  
9. FREQ BAND : it is a range of freq   
For band n78 => n78 (3.3-3.8 GHz) and NR-ARFCN range: 620000 → 680000
  
FR1(sub6) and FR2(mmwave)   
1. FR1 support subcarrier spacing 15,30,60 Khz. 
   FR2 support subcarrier spacing 120,240,960 Khz.  
2. Band support in fr1 and fr2
   FR1-FDD : n1,n2,n3,n5,n7,n8,n12,n13,n14,n18,n20,n24,n25,n26,n28,n30,n65,n66,n70,n71,n74,n85,n91,n92,n93,n94  
   FR1-TDD : n34,n38,n39,n40,n41,n46,n47,n48,n50,n51,n53,n77,n78,n79,n90,n96,n101,n102  
   FR1-SDL : n29,n67,n75,n76  
   FR1-SUL : n80,n81,n82,n83,n84,n86,n89,n95,n97,n98,n99  
   FR2-TDD : n257,n258,n259,n260,n261,n262,n263  
  
10.
Point A = Lowest subcarrier of the carrier.  
ARFCN-PointA = ARFCN of point A    
OFFSETTOPOINTA = The “gap” between Point A and CRB of SSB   
KSSB = The gap between the SSB and CRB of SSB.
  
fSSB START = fPointA + (OFFSETTOPOINTA + kSSB) x 15kHz(SCS)
  
12. BWP:  
BWP is a mechanism to divide a whole channel band into multiple segments and switch among the subbands depending on situation.  
For each carrier, you can configure up to 4 DL BWPs and up to 4 UL BWPs for a UE.   
But Only one DL and one UL BWP are active at a time  
Minimum bandwidth of a BWP should be equal or larger than SSB Bandwidth,but It is not mandatory for every BWP should transmit SSB  
There are roughly 3 ways of BWP switching : Timer based, DCI based, RRC Based  
It would require a certain amount of time to switch between BWPs and the minimum switching time is up to UE capability which should be informed to network via UE capability Information.
  
Why BWP Exists
1. UE Power Saving: UE processes only the active BWP instead of monitoring a 100 MHz carrier  
2. Multi-Numerology Support: Different BWPs can have different numerologies
  

EXAMPLE:
PRB0 BWP0
PRB1
PRBn

PRB0 BWP1
PRB1
PRBn

PRB0 BWP2
PRB1
PRBn

BWP types: These are defined in RRC message  
Initial BWP,   
firstActiveBWP: These are defined in RRC message  
Default BWP
regular BWPs
  
15. CHANNELS:  
Everything (system info, control signals, user data) over the air is transmitted in radio frames,  
and what goes into those frames is determined by physical channels like PBCH,PRACH, PDCCH, PDSCH, PUCCH , PUSCH, etc.   
🔹 Coreset → tells UE when and where PDCCH is transmitted  
🔹 PDCCH → tells you about PDSCH  
🔹 PDSCH → carries the actual message/data
  
1. When RLC sends data, data is mapped to the LCID so MAC knows what type of data it is receiving.  
2. MAC create MAC PDU 
   MAC will multiplex and prioritize based on different types of data.  
   MAC PDU  
    ├─ DTCH data
    └─ DCCH data
3. MAC schedules transmission
   * chooses MCS  
   * chooses RBs
   * Assigns HARQ process  
4. MAC sends transport block + parameter to PHY  
5. PHY processes the data
   * CRC attachment  
   * Channel coding (LDPC)
   * Rate matching  
   * modulation
   * radio resource mapping  
6. PHY transmits on physical channel 
  
Logical channel : Data is transfer from rlc to mac using logical channel.
                  Data is not physically transmitted “through” a logical channel.  
                  When RLC sends data, data is mapped to the LCID so MAC knows what type of data it is receiving.  
  
5 type of logical channel:   
BCCH,PCCH,CCCH,DCCH,DTCH
  
Transport channel : data is transfer from mac to phy using transport channel   
6 type of transport channel:   
BCH,RACH,PCH,DL-SCH,UL-SCH
  
Physical channel : data is transfer from phy to air using radio frame and  what goes in the radio frame is determined by physical channel.    
6 type of transport channel:  
PBCH,PRACH, PDCCH, PDSCH, PUCCH , PUSCH
  
16. SSB ( Synchronization Signal Block)  
signal for establishing downlink synchronization. It gives the UE cell and MIB info.   
4 OFDM SYMBOL IN 20RB 
  
SSB: SS(PSS+SSS)+PBCH  
PSS + SSS → cell ID and frame timing  
PBCH -> carries MIB 
  
UE need SSB for continuous downlink synchronization even after ue attach as it contain the frame timing so ue can align with the symbol boundry. 
  
1. Downlink Synchronization   
SSB contain the frame timing so UE can align with the symbol boundry.   
2. Mobility Measurements  
UE measure SSB of serving and neighbor cell.   
UE calculate the SSB (RSRQ,RSRP,SINR) and send measurement report to gnb   
3. Beam management (Beam tracking/beam switching)  
cell transmit multiple beam and each beam carry SSB.   
UE measure SSB of each beam and select the best beam   
If current beam become weak then UE switch to better beam,   
4. Detech RLF   
weak SSB of serving cell result in UE going out-of-syn   
after N310 count ue start t310 timer  
after t310 timer expire, RLF is declared 
  
SSB Burst: A short time window (about 5 ms) during which multiple SSBs may be transmitted, often in different beam directions.  
PositionsInBurst: it tell UE the OFDM symbol positions of SSBs which is transmitted in this burst.
  
17. MIB SIB   
There are 21 SIBs defined in 3GPP  
periodic sib and on request sibs 
  
MIB (In PBCH in SSB)     : carries basic cell info, SIB1 PDCCH config (CORESET0), DMRS position etc  
SIB1 (carried by PDSCH ) : carries informations for UE to perform the initial attachment procedure (PRACH Configuration)   
SIB2 : carries cell reselection info   
SIB3 : INTRA FREQ NBR  
SIB4 : INTER FREQ NBR  
SIB5 : EUTRA NBR  
SIB19: Satellite assistance information
  
what is dmrs or demodulation reference signal   
we send a ue specific known reference signal along with the data so the receiver can compare the received dmrs and known dmrs to estimate the channel effects and equalize the data.
  

r=h⋅s+n
r = received signal   
h = channel effect   
s = transmitted signal   
n = noise 
  
compare the received dmrs vs know dmrs to compute h   
s = r/h
  
Modulation is the process of encoding information onto a carrier signal so it can be transmitted over the air.  
QPSK, 16QAM , 64QAM , 256QAM 
  
Coreset : tells UE when and where PDCCH is transmitted  
CORESET #0: Carries PDCCH scheduling SIB1
  
CSI-RS: CSI describes the current radio channel condition between the UE and the gNB.  
How CSI is obtained
   gNB sends CSI-RS (Channel State Information Reference Signal)  
   UE measures the channel  
   UE sends CSI feedback on uplink  
  
SRB0 = it is predefined which gnb and ue already know (msg 3 rrc_setup_req is send in srb0)  
SRB1 = gnb make the srb1 after the rrc_setup_req is recived and send it in rrc_setup   
SRB2 = it is configured by the network after security activation. (in UCS during PDU setup)
  
13. SYNCHRONIZATION (when and where)  
Donwlink Synchronization :  
Uplink Synchronization :
  
The question is "At which subframe and at which OFDM symbol(s), the Sync signal will be placed"   
* CASE A (PERIODIC TRANSMISSION):                          Put the synchronization signal in a special location in time and frequency domain in a predefined timing interval.  
* CASE B (PERIODIC RESOUCE WITH TIME AND FREQ SHIFTING):   The location of synchnronization can be shifted in time and/or frquency domain within a certain window.  
* CASE C (ON DEMAND):                                      Network does not transmit the sync signal all the time. It transmit the sync signal only when it gets the transmission request from UE.  
* CASE D (PREAMBLE BASED) :                                Network Transmit the synchronization signal at the beginning of each downlink frame as a preamble and UE aquire the synchronization from the preamble.
  
RACH PROCEDURE:
RACH is done to achive Uplink Synchronization  
Two types of RACH Process :   
Contention based (Multiple UE can have same preamble)  
Non Contention Based (Dedicated preamble assigned to the UE)
  
Preamble: UE transmits the preamble on the PRACH.
          Uplink signal transmitted by UE to GNB during RACH procedure to request inital access   

  
   GNB will periodically transmit the SSB across all beam at predefined ssb freq. 
   UE dont know the carrier freq of SSB, so the UE use the brute force search and scan all the predefined ssb freq.  
   ssb time duration and bandwidth is fixed. (4 OFDM symbol in 20 RB)    
   UE pick the SSB with strongest signal power.   
   from SSB, UE get the time offset to transmit the RACH signal.   
  
1. UE ramdonly select one of the availble preamble which is a Zadoff chu sequence (predefined 1-64) and tramsmit it on the RACH (PRACH channel)  
2. gnb dont know the RACH timing but it know the time window, so to find the rach timing it correlate all 64 seq with the received signal over a al time interval.
   there will be high corelation only when the timing are aligned and with same seq.  
3. gnb send msg2(RAR) that include timing advance (ul signal is aligned with slot boundry), uplink grant and TCRNTI.   
4. ue send msg3(rrc setup request) over SRB0 that include the ue identity using the uplink grant received in RAR.  
5. gnb recevie the msg3 , choose the one with strongest power, replace crnti = tcrnti, create sib1 and send the rrc setup(msg4) with ue identity.   
6. ue will receive msg4 and if the ue identity matches then the contention is resolved otherwise restart rach OR (t300 timer expire)
  
gnb send rrc setup with ue identity which include SRB1 config   
UE send the rrc setup complete which include the NAS msg(registration request)  
gnb select the amf for this ue based on: PLMN, slice, TAC, and send initial_ue_msg which include id, NAS, establishment cause, userlocationinfo, slice
  
AUTENTICATION REQ : to verity the UE and network are legitimate and compute security key Kamf.  
SECURITY REQ : to enable  integrity and ciphering of NAS msg  
ICS : 
   Provide UE context to GNB  
   Trigger RRC Security Mode Command   
   Trigger UE capability enquiry  
PDU SESSION RESOUCSE SETUP REQ: create drb and map qos flow , share the F1u/NGU tunnel info btw CN/CU/DU 
  
Integrity: Ensure the msg was not changed   
Ciphering: Encrypt the msg content 
  
Authentication Process:
K is the root of trust and is master key for the authentication and security of msg. 
  
UDM already know the UE   
1  UE long term secret key (K)  
2. Subscriber identity (SUPI, IMSI)  
3. authentication method (5G-AKA/EAP-AKA)  
4. Subcription data
  
UE (via USIM) can use K. USIM application inside simcard store  
1. K   
2. SUPI / IMSI  
3. Operator parameter 
  
Using K, the UDM generate the authentication vector that contain   
1. RAND random challenge   
2. AUTN authentication token   
3. XRES expected response (kept in the network)
  
The AMF send the RAND and the AUTN to the UE in NAS Authentication request.  
The USIM uses K and RAND to compute RES, CK, IK, and MAC.  
The UE compare the MAC value which is inside AUTN if they match then the network is valid.   
The UE send RES it to the AMF.   
The AUSF compare the res with xres, if they match then the ue is valid.   

SECURITY PROCESS:   
The UE send the ue sercurity supported in registration request to CN.   
CN/UE calculate the kamf during authentication process.   
AMF select the security algo supported at CN and UE and then calculate the k_nasint, k_nasenc key using kamf and selected security algo   
AMF send the selected algo in security mode cmd to the UE.  
Using the Kamf and selected algo, UE compute the k_nasint, k_nasenc key on its end and send security mode compelte (which is first ciphered and integrity protected msg).   
Now all nas msg will be integrity and cryphered. 
  
<pre>
ALL KEY GRAPH: 
K  
 └──> CK IK                                           CK or IK = AKA(K + RAND +AUTN)
        └──> K_AUSF                                   K_AUSF = KDF(CK||IK,FC = 0x6A,SNname)  
               └──> K_SEAF                            K_SEAF = KDF(K_AUSF,FC = 0x6C,SNname)  
                     └──> K_AMF                       K_AMF = KDF(K_SEAF, FC=0x6D, SUPI, ABBA)  
                           ├─ K_NASenc                K_NASenc = KDF(K_AMF, FC=0x68, NAS_ciphering_algorithm)  
                           ├─ K_NASint                K_NASint = KDF(K_AMF, FC=0x69, NAS_integrity_algorithm)  
                           └──>  K_gnb                K_gNB = KDF(K_AMF, FC=0x6E, UL_NAS_COUNT, Access Type, PLMN)  
                                    ├─ K_RRCint  
                                    ├─ K_RRCenc
                                    └─ K_UPen
</pre>
  
ICS
ICS provide UE context to the GNB like UE security capability and K_gnb key.  
CU select the security algo and use kgnb and security algo to generate the key for ciphering and integrity (k_rrc_int,k_rrc_enc,k_up_enc)  
CU send security mode cmd to UE with selected integrity and ciphering algo   
UE calculate key using kgnb and security algo in it end and send security mode complete  
now all the RRC msg will be integrity and cryphered.   

UE CAPABILITY:   
CU send ue capability enquiry which include requested frequencyBandList   
CU store the response and send it to CN also.  
  
PDU SESSION SETUP:   
QOS (Quality of service) : set of rules that define how traffic is control in terms of priority, delay, bandwidth, and reliability.  
GBR and non GBR (guaranteed data rate): A GBR flow has a minimum guaranteed throughput.
  
1. AMF send PDU Session Resource Setup Request with UPF tunnel info(Tunnel id+IP) and pdu_session_setup_list which contain qos_flow_list.  
2. QOS Flow mapping 
   The gNB RRC decides the number of DRB and the QoS flow grouping policy during PDU Session setup. and  
   After the DRBs are created, SDAP mapped the qos flow to drb and during data transfer it willl do packet mapping.   
   Multiple qos flow can be mapped to same drb. GBR flow often get dedicated drb and non GBR flow often multiflexed.   
   PDU Session 10  
      ├── QoS Flow QFI=1 → VoNR (GBR) → DRB 1
      └── QoS Flow QFI=5 → Internet (non-GBR) → DRB 2  
3. gNB send UCS with cu f1u tunnel info to the DU.  
4. du send UCS response with du f1u tunnel info.  
5. gnb send rrc reconfig ue.  
6. gnb send pdu_session_setup_response with the ngu tunnel info.
  

pdu session :  cn tunnel id/ endpoint , and qos flow setup   
ucs : (srb2)srbtosetup, drbtosetup(CU tunnel id /endpoint), measconfig  
UCS resp :  drbsetuplist (du tunnel id/endpoint), dutocucontainer (measgap, cellgroupconfig)  
rrc reconfig : drbtoaddmod , srbtoaddmod , measconfig , mastercellgroupconfig   

  



IE RELATED:   
UE can be connected to two type of cell,   
master cell group config:   
Secondry cell group config: 
  
Full config and delta config => cu tell the du to update and replace the configration resptivly.
RRC Reconfiguration: measconfig, radiobearerconfig, cellgroupconfig
cellgroupconfig: PHY,MAC,RLC config , Spcellconfig 

