
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11428.8 | 0.0372605 | 1192.42ms | 56369 | 1280 | 3931.77 | 4703.7 | 0.0195197 | 0.454384 | 2.30423 | 0.154092 | 3.62428e-05 | 6.91592e-06 | 2.09279e-06 | 1(Win) | true |
| simdjson (stage-1) | 10725.7 | 0.039443 | 1217.74ms | 56369 | 320 | 1250.61 | 5012.06 | 0.039514 | 0.484047 | 2.59153 | 0.103035 | 3.69219e-05 | 6.3754e-06 | 1.10877e-07 | 2(Loss) | true |
