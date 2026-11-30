
----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1547.98 | 0.141925 | 1028.29ms | 4630 | 2560 | 41955.8 | 2852.43 | 0.195489 | 3.25654 | 10.6786 | 0.804968 | 0.000320009 | 4.31965e-05 | 1.51863e-05 | 1(Win) | true |
| Glaze | 961.099 | 0.0720191 | 1203.78ms | 4630 | 160 | 1751.63 | 4594.23 | 0.382032 | 5.31037 | 9.80821 | 0.685961 | 0.000302376 | 8.63931e-05 | 2.96976e-05 | 2(Loss) | true |
