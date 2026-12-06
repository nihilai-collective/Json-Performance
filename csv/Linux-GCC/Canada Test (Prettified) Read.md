
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2094.8 | 0.0892315 | 7651.41ms | 5373214 | 160 | 7.62325e+08 | 2.4462e+06 | 0.0131071 | 2.4161 | 12.1471 | 2.33523 | 0.00538752 | 0.0605471 | 0.000765164 | 1(Win) | true |
| simdjson (ondemand) | 1945.29 | 0.0938812 | 8214.7ms | 5373214 | 80 | 4.89266e+08 | 2.6342e+06 | 0.214759 | 2.58879 | 13.3052 | 2.25963 | 0.00540922 | 0.0612083 | 0.00150967 | 2(Loss) | true |
