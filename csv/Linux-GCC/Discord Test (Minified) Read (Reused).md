
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2104.67 | 0.0378743 | 3635.77ms | 56369 | 4890 | 457625 | 25542 | 0.00728958 | 2.39771 | 11.1938 | 2.17281 | 0.00361045 | 2.32147e-05 | 1.00456e-05 | 1(Win) | true |
| simdjson (ondemand) | 1508.94 | 0.0347396 | 4680.12ms | 56369 | 4890 | 749021 | 35626.1 | 0.0800627 | 3.35389 | 13.6224 | 2.33559 | 0.0117591 | 5.45558e-05 | 3.57925e-05 | 2(Loss) | true |
