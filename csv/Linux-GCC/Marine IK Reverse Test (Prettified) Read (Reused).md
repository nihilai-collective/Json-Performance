
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1565.93 | 0.191312 | 7056.54ms | 7351818 | 80 | 5.86972e+09 | 4.47735e+06 | 0.0520784 | 3.22629 | 13.6256 | 2.7584 | 0.0111617 | 0.180178 | 0.00400483 | 1(Win) | true |
| simdjson (ondemand) | 961.037 | 0.33632 | 5263.69ms | 7351818 | 30 | 1.80608e+10 | 7.29549e+06 | 0.372686 | 5.26762 | 24.544 | 4.8876 | 0.0105599 | 0.431691 | 0.00600584 | 2(Loss) | true |
