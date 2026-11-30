
----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8370.16 | 0.180888 | 7260.42ms | 10018896 | 320 | 1.3644e+09 | 1.14153e+06 | 0.122606 | 0.598125 | 2.24537 | 0.299752 | 0.00104608 | 0.0251237 | 0.000227105 | 1(Win) | true |
| Glaze | 4088.08 | 0.138942 | 7295.48ms | 9930228 | 80 | 8.28775e+08 | 2.31654e+06 | 0.0610877 | 1.2331 | 4.414 | 0.474254 | 0.000779659 | 0.0224336 | 0.000358374 | 2(Loss) | true |
| simdjson (reflection) | 368.842 | 1.68665 | 7760.23ms | 10018896 | 30 | 5.727e+12 | 2.59047e+07 | 0.219301 | 11.7567 | 35.8496 | 5.2464 | 0.0164183 | 0.29017 | 0.145594 | 3(Loss) | true |
