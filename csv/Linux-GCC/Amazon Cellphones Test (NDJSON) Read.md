
----
### Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5288.2 | 0.281664 | 5694.83ms | 277673 | 40 | 795746 | 50075.6 | 0.0465513 | 0.958099 | 4.03514 | 0.658541 | 0.00530651 | 5.40204e-06 | 4.14156e-06 | 1(Win) | true |
| simdjson (ondemand) | 4591.17 | 0.14013 | 6521.18ms | 277673 | 4890 | 3.19441e+07 | 57678.1 | 0.0762996 | 1.10754 | 4.49122 | 0.722105 | 0.00358202 | 4.56688e-06 | 2.83763e-06 | 2(Loss) | true |
