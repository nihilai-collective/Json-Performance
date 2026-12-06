
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13402.5 | 0.07032 | 4008.47ms | 461466 | 30 | 15995 | 32836.2 | 0.00751148 | 0.384707 | 2.02795 | 0.131945 | 0.000140928 | 4.62295e-06 | 3.97285e-06 | 1(Win) | true |
| simdjson (stage-1) | 11869.9 | 0.0255322 | 4447.19ms | 461466 | 4890 | 438198 | 37076 | 0.239904 | 0.431858 | 2.35067 | 0.0920372 | 1.60974e-05 | 4.16695e-06 | 3.03337e-06 | 2(Loss) | true |
