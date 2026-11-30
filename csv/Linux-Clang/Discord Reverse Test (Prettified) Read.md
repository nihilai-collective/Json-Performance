
----
### Discord Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 932.379 | 0.0175329 | 9368.78ms | 83958 | 4890 | 1.10855e+06 | 85875.6 | 0.0332589 | 5.41888 | 25.0678 | 5.15912 | 0.00750818 | 4.7979e-05 | 3.51135e-05 | 1(Win) | true |
| simdjson (ondemand) | 311.316 | 0.0490169 | 6810.93ms | 83958 | 640 | 1.01717e+07 | 257194 | 0.125361 | 16.2392 | 93.9132 | 18.807 | 0.0212031 | 8.84929e-05 | 6.16752e-05 | 2(Loss) | true |
