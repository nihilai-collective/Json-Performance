
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1687.63 | 0.0673827 | 4291.16ms | 53331 | 640 | 263926 | 30137.2 | 0.0966206 | 3.03411 | 10.9337 | 1.9944 | 0.0103841 | 1.37994e-05 | 4.95139e-06 | 1(Win) | true |
| simdjson (ondemand) | 1241.88 | 0.0261533 | 5384.93ms | 53331 | 4890 | 560997 | 40954.3 | 0.109681 | 4.09574 | 15.5882 | 3.00947 | 0.0162985 | 2.41498e-05 | 1.11508e-05 | 2(Loss) | true |
