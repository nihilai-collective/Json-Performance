
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13379.2 | 0.144118 | 3981.33ms | 461466 | 30 | 67418.6 | 32893.5 | 0.0327212 | 0.377983 | 2.02795 | 0.131947 | 6.38545e-05 | 9.4626e-06 | 7.94569e-06 | 1(Win) | true |
| simdjson (stage-1) | 11939.9 | 0.0561206 | 4421.5ms | 461466 | 320 | 136923 | 36858.7 | 0.278464 | 0.426945 | 2.35067 | 0.0920372 | 0.000175616 | 1.02933e-06 | 1.0835e-07 | 2(Loss) | true |
