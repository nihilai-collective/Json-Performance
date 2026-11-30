
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1231.8 | 0.107678 | 1650.51ms | 11812 | 2560 | 248233 | 9144.97 | 0.008239 | 4.12653 | 18.1094 | 3.38165 | 0.00538082 | 4.50416e-05 | 2.24547e-05 | 1(Win) | true |
| simdjson (ondemand) | 1052.93 | 0.137681 | 1803.14ms | 11812 | 320 | 69430.1 | 10698.5 | 0.198991 | 4.81525 | 20.296 | 3.52684 | 0.00748444 | 6.50821e-05 | 3.38639e-05 | 2(Loss) | true |
