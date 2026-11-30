
----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 21959.3 | 0.202777 | 761.796ms | 9255 | 160 | 106.285 | 401.938 | 0.0186561 | 0.257536 | 0.987034 | 0.127715 | 0.00010805 | 1.21556e-05 | 5.40249e-06 | 1(Win) | true |
| Glaze | 4390.82 | 0.114031 | 926.838ms | 9255 | 2560 | 13450.9 | 2010.16 | 0.39856 | 1.19054 | 4.81297 | 0.814263 | 0.000141857 | 3.89148e-05 | 1.26199e-05 | 2(Loss) | true |
| simdjson (reflection) | 525.743 | 0.131289 | 2415.51ms | 9255 | 2560 | 1.24367e+06 | 16788.1 | 0.120081 | 9.65041 | 38.1081 | 7.29694 | 0.0162736 | 7.55926e-05 | 2.84475e-05 | 3(Loss) | true |
