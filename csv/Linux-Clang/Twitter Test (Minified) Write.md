
----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16383.2 | 0.182108 | 3539.66ms | 475954 | 2560 | 6.51678e+06 | 27705.5 | 0.41564 | 0.307474 | 1.0967 | 0.142875 | 0.000281795 | 0.000405102 | 1.35608e-05 | 1(Win) | true |
| Glaze | 5977.93 | 0.161588 | 8384.81ms | 475954 | 4890 | 7.36133e+07 | 75930.1 | 0.175052 | 0.841445 | 2.36401 | 0.337293 | 0.000355067 | 0.0152814 | 8.95766e-05 | 2(Loss) | true |
