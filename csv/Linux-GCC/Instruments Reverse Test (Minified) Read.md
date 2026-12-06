
----
### Instruments Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 652.193 | 0.0640589 | 8476.26ms | 108313 | 320 | 3.29396e+06 | 158382 | 0.0300923 | 7.80418 | 36.6299 | 7.21792 | 0.0100695 | 9.83839e-06 | 3.43334e-06 | 1(Win) | true |
| simdjson (ondemand) | 244.677 | 0.0789105 | 5457.16ms | 108313 | 160 | 1.77567e+07 | 422170 | 0.201755 | 20.7275 | 90.4879 | 18.3995 | 0.090395 | 3.56605e-05 | 2.55625e-05 | 2(Loss) | true |
