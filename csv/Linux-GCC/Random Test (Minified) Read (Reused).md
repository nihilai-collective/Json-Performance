
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1749.59 | 0.0509796 | 7017.36ms | 409725 | 1280 | 1.65926e+07 | 223334 | 0.239899 | 2.88045 | 14.1872 | 2.70467 | 0.00574325 | 0.00592639 | 1.21194e-05 | 1(Win) | true |
| simdjson (ondemand) | 1249.49 | 0.14768 | 9292.32ms | 409725 | 640 | 1.36504e+08 | 312723 | 0.0331404 | 4.04021 | 17.0334 | 3.12218 | 0.0107068 | 0.0131145 | 8.84778e-05 | 2(Loss) | true |
