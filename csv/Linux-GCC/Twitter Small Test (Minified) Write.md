
----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8457.52 | 0.162584 | 750.112ms | 2963 | 320 | 94.4237 | 334.109 | 0.0589601 | 0.681076 | 1.54337 | 0.238947 | 0.000337496 | 1.26561e-05 | 1.05467e-06 | 1(Win) | true |
| simdjson (reflection) | 7110.45 | 0.0561624 | 756.225ms | 2963 | 640 | 31.8817 | 397.406 | 0.308083 | 0.798125 | 1.85251 | 0.282821 | 0.000337496 | 2.47848e-05 | 1.05467e-06 | 2(Loss) | true |
| Glaze | 5694.66 | 0.215932 | 769.137ms | 2963 | 4890 | 5613.99 | 496.209 | 1.27263 | 0.970689 | 2.95849 | 0.455282 | 0.000339842 | 3.76836e-05 | 9.86951e-06 | 3(Loss) | true |
