
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3107.31 | 0.053157 | 4270.3ms | 108313 | 160 | 49961.1 | 33242.7 | 0.00355329 | 1.62811 | 7.12553 | 1.43108 | 0.00259035 | 8.54006e-06 | 4.61625e-06 | 1(Win) | true |
| Glaze | 2458.26 | 0.0225322 | 5110.35ms | 108313 | 4890 | 438348 | 42019.7 | 0.147901 | 2.05286 | 9.35759 | 1.76218 | 0.00287639 | 1.49344e-05 | 9.50438e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2242.16 | 0.0729151 | 5578.19ms | 108313 | 40 | 45136 | 46069.6 | 0.0441528 | 2.25688 | 10.4265 | 1.78558 | 0.00280645 | 1.80034e-05 | 1.24639e-05 | 3(Loss) | true |
| simdjson (reflection) | 1790.72 | 0.0289771 | 6696.39ms | 108313 | 1280 | 357623 | 57683.7 | 0.129826 | 2.81773 | 12.4823 | 1.7828 | 0.00192891 | 2.07443e-05 | 1.37333e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1576.48 | 0.332731 | 7531.06ms | 108313 | 80 | 3.80244e+06 | 65522.8 | 0.0473275 | 3.17127 | 14.0468 | 2.35461 | 0.00275117 | 1.38488e-05 | 5.88572e-06 | 5(Loss) | true |
