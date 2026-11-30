
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1749.04 | 0.0246832 | 4154.37ms | 56369 | 2560 | 147342 | 30735.6 | 0.0746015 | 2.8969 | 13.1796 | 2.45479 | 0.00533693 | 2.61461e-05 | 1.71027e-05 | 1(Win) | true |
| simdjson (ondemand) | 1426.19 | 0.0209249 | 4887.17ms | 56369 | 4890 | 304204 | 37693.3 | 0.0610754 | 3.54339 | 14.6914 | 2.346 | 0.0124678 | 2.53842e-05 | 1.18595e-05 | 2(Loss) | true |
