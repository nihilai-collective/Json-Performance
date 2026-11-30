
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1350.07 | 0.0399118 | 1026.36ms | 4215 | 4890 | 6905.52 | 2977.44 | 0.156254 | 3.7918 | 17.439 | 3.11152 | 0.000853898 | 5.90451e-05 | 1.97464e-05 | 1(Win) | true |
| simdjson (reflection) | 982.139 | 0.031291 | 1140.76ms | 4215 | 4890 | 8020.44 | 4092.84 | 0.0316014 | 5.17859 | 21.3654 | 4.48327 | 0.00135183 | 8.23333e-05 | 2.94013e-05 | 2(Loss) | true |
| Glaze | 980.8 | 0.0415749 | 1139.1ms | 4215 | 2560 | 7432.53 | 4098.43 | 0.00780657 | 5.20317 | 23.5718 | 4.68161 | 0.00163247 | 7.59935e-05 | 9.45285e-06 | 3(Loss) | true |
| simdjson (ondemand) | 911.549 | 0.0541667 | 1168.66ms | 4215 | 320 | 1825.79 | 4409.79 | 0.00467688 | 5.59853 | 25.6209 | 4.22112 | 0.00281139 | 5.63464e-05 | 9.6382e-06 | 4(Loss) | true |
