
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2292.28 | 0.176083 | 5673.96ms | 466906 | 160 | 1.87189e+07 | 194250 | 0.488869 | 1.07984 | 1(Win) | true |
| Glaze | 1937.47 | 0.0710783 | 6584.91ms | 466906 | 1280 | 3.41564e+07 | 229823 | 0.529182 | 1.27765 | 2(Loss) | true |
| simdjson (reflection) | 1910.93 | 0.193035 | 6563.43ms | 466906 | 160 | 3.23713e+07 | 233015 | 0.293919 | 1.29535 | 3(Loss) | true |
| Jsonifier (two-stage) | 1754.75 | 0.380143 | 7323.9ms | 466906 | 80 | 7.4441e+07 | 253755 | 0.205632 | 1.41072 | 4(Loss) | true |
| simdjson (ondemand) | 1113.92 | 0.126517 | 5436.61ms | 466906 | 320 | 8.18463e+07 | 399738 | 0.137625 | 2.2224 | 5(Loss) | true |
