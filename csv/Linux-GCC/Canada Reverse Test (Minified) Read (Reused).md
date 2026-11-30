
----
### Canada Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 900.648 | 0.0353485 | 8090.53ms | 2090234 | 160 | 9.79356e+07 | 2.2133e+06 | 0.137594 | 5.60595 | 25.0515 | 4.9989 | 0.0269007 | 0.13061 | 0.000717943 | 1(Win) | true |
| simdjson (ondemand) | 836.999 | 0.0715714 | 8607.01ms | 2090234 | 160 | 4.64879e+08 | 2.38161e+06 | 0.0527301 | 6.02311 | 29.411 | 5.31772 | 0.0222863 | 0.155253 | 0.000734104 | 2(Loss) | true |
