
----
### Discord Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 698.002 | 0.126829 | 8375.97ms | 56369 | 40 | 381652 | 77016.5 | 0.0260943 | 7.23889 | 33.5744 | 7.18884 | 0.0104171 | 3.19324e-05 | 1.37487e-05 | 1(Win) | true |
| simdjson (ondemand) | 198.122 | 0.062691 | 7111.72ms | 56369 | 640 | 1.85185e+07 | 271336 | 0.21979 | 25.6115 | 139.873 | 28.1052 | 0.0392658 | 0.000104861 | 4.36854e-05 | 2(Loss) | true |
