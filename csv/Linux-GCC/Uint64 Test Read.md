
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2620.32 | 0.0491052 | 748.174ms | 1213 | 1280 | 60.1557 | 441.475 | 0.00672416 | 2.14016 | 10.1698 | 2.53339 | 0.000839216 | 9.46775e-05 | 1.28813e-06 | 1(Win) | true |
| simdjson (stage-1) | 1181.3 | 0.149267 | 803.631ms | 1213 | 640 | 1367.44 | 979.267 | 0.084335 | 4.53496 | 26.6447 | 5.99341 | 0.00082569 | 0.000112067 | 0 | 2(Loss) | true |
