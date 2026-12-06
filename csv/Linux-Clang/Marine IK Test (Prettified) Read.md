
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13906.2 | 0.149521 | 6501.24ms | 7351818 | 320 | 1.81856e+08 | 504181 | 0.232685 | 0.361792 | 1.64084 | 0.0664891 | 0.00231424 | 0.0211307 | 3.38564e-06 | 1(Win) | true |
| simdjson (stage-1) | 13788.5 | 0.0957589 | 6555.76ms | 7351818 | 640 | 1.51738e+08 | 508485 | 0.164849 | 0.366973 | 1.58986 | 0.0660413 | 0.000872997 | 0.0211782 | 9.83919e-06 | 2(Loss) | true |
