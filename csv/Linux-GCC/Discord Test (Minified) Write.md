
----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13458.4 | 0.0381453 | 1142.59ms | 56369 | 4890 | 11352.3 | 3994.35 | 0.299467 | 0.376664 | 1.36923 | 0.22131 | 0.000266945 | 1.00855e-05 | 3.21066e-06 | 1(Win) | true |
| simdjson (reflection) | 13059.2 | 0.0240897 | 1157.84ms | 56369 | 4890 | 4808.58 | 4116.45 | 0.0339027 | 0.390749 | 1.6769 | 0.268392 | 0.000188979 | 9.59207e-06 | 2.48509e-06 | 2(Loss) | true |
| Glaze | 6219.32 | 0.0574474 | 1611.9ms | 56369 | 2560 | 63121.4 | 8643.66 | 0.43165 | 0.808398 | 3.05349 | 0.466196 | 8.30812e-05 | 1.22796e-05 | 4.44892e-06 | 3(Loss) | true |
