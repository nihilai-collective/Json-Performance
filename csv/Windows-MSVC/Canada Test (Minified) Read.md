
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 587.587 | 1.00025 | 5492.59ms | 2251027 | 80 | 1.06838e+11 | 3.6535e+06 | 6.21086 | 4.21348 | -(Win) | false |
| Jsonifier (two-stage) | 560.433 | 0.751608 | 5852.21ms | 2251027 | 80 | 6.63112e+10 | 3.83051e+06 | 0.721455 | 4.41767 | 2(Loss) | true |
| simdjson (ondemand) | 192.061 | 1.59237 | 7683.13ms | 2251027 | 30 | 9.5037e+11 | 1.11774e+07 | 0.853299 | 12.8907 | 3(Loss) | true |
| Glaze | 179.524 | 0.994814 | 8393.58ms | 2251027 | 40 | 5.66058e+11 | 1.1958e+07 | 1.34263 | 13.791 | 4(Loss) | true |
