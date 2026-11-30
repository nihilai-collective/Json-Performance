
----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8455.8 | 0.175225 | 7164.73ms | 10018896 | 30 | 1.17609e+08 | 1.12997e+06 | 0.0598981 | 0.592764 | 2.2491 | 0.303541 | 0.00107163 | 0.0249375 | 0.000210875 | 1(Win) | true |
| Glaze | 4018.05 | 0.284697 | 7349.04ms | 9930228 | 30 | 1.35075e+09 | 2.35692e+06 | 0.0650357 | 1.24961 | 4.4153 | 0.474313 | 0.000795672 | 0.0224303 | 0.000313313 | 2(Loss) | true |
| simdjson (reflection) | 327.148 | 2.15576 | 8724.07ms | 10018896 | 30 | 1.18926e+13 | 2.92063e+07 | 1.05553 | 12.1648 | 35.9044 | 5.26016 | 0.0176208 | 0.290985 | 0.139218 | 3(Loss) | true |
