
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11675.3 | 0.0652016 | 1177.39ms | 56369 | 80 | 721.028 | 4604.4 | 0.0797513 | 0.453441 | 2.30428 | 0.154092 | 6.83e-05 | 1.06441e-05 | 0 | 1(Win) | true |
| simdjson (stage-1) | 10521.5 | 0.0559549 | 1223.62ms | 56369 | 40 | 326.933 | 5109.3 | 0.45784 | 0.485263 | 2.59153 | 0.103035 | 7.14045e-05 | 7.0961e-06 | 0 | 2(Loss) | true |
