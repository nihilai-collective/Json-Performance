
----
### Discord Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 959.509 | 0.0671884 | 9169.02ms | 83958 | 80 | 251481 | 83447.5 | 0.0795593 | 5.37062 | 24.2807 | 5.18553 | 0.00747249 | 5.82136e-05 | 4.1092e-05 | 1(Win) | true |
| simdjson (ondemand) | 292.792 | 0.043411 | 7146.97ms | 83958 | 1280 | 1.80391e+07 | 273465 | 0.14364 | 17.3943 | 93.953 | 18.8222 | 0.0254553 | 2.9935e-05 | 1.74566e-05 | 2(Loss) | true |
