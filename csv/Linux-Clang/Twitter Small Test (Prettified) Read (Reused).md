
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3553.38 | 0.489436 | 846.482ms | 3808 | 2560 | 64053.7 | 1022.01 | 0.368159 | 1.48887 | 4.94564 | 0.849265 | 0.000529211 | 5.99068e-05 | 1.87722e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2929.27 | 0.388489 | 864.193ms | 3808 | 2560 | 59384.4 | 1239.76 | 0.159749 | 1.78562 | 6.44564 | 0.894695 | 0.000529518 | 5.01617e-05 | 8.51415e-06 | 2(Loss) | true |
| Glaze | 2761.22 | 0.190126 | 909.815ms | 3808 | 4890 | 30576.2 | 1315.21 | 0.10343 | 1.8894 | 7.88524 | 1.36371 | 0.00027689 | 6.27782e-05 | 2.15347e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1362.93 | 0.137047 | 1007.25ms | 3808 | 4890 | 65207.4 | 2664.55 | 0.229888 | 3.76205 | 13.2014 | 2.10793 | 0.000627674 | 7.40557e-05 | 1.82051e-05 | 4(Loss) | true |
