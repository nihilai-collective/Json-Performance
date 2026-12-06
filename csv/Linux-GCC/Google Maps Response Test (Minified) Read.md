
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10170.9 | 0.0833769 | 826.235ms | 11812 | 4890 | 4169.92 | 1107.55 | 0.412676 | 0.52298 | 2.52582 | 0.175669 | 8.51098e-05 | 1.64818e-05 | 3.84345e-06 | 1(Win) | true |
| simdjson (stage-1) | 9572.81 | 0.195561 | 841.439ms | 11812 | 40 | 211.833 | 1176.75 | 0.0269175 | 0.55691 | 2.81519 | 0.117084 | 8.46597e-05 | 1.69319e-05 | 4.23298e-06 | 2(Loss) | true |
