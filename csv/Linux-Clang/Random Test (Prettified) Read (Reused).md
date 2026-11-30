
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2358.8 | 0.0306562 | 8345.26ms | 676745 | 640 | 4.50284e+06 | 273611 | 0.119607 | 2.14191 | 10.0356 | 1.78216 | 0.00473472 | 0.0165556 | 5.80213e-06 | 1(Win) | true |
| simdjson (ondemand) | 1841.17 | 0.128403 | 5148.91ms | 676745 | 160 | 3.24143e+07 | 350535 | 0.127628 | 2.74506 | 11.4697 | 1.89836 | 0.00944388 | 0.023227 | 3.19544e-06 | 2(Loss) | true |
