
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1410.59 | 0.177307 | 7394.96ms | 108313 | 1280 | 2.15786e+07 | 73228.4 | 0.000533431 | 1.75433 | 1(Win) | true |
| Jsonifier (two-stage) | 1023.12 | 0.17401 | 5154.93ms | 108313 | 1280 | 3.95061e+07 | 100961 | 0.0502728 | 2.41894 | 2(Loss) | true |
| Glaze | 900.151 | 0.630574 | 5941.27ms | 108313 | 30 | 1.57081e+07 | 114753 | 0.405401 | 2.74959 | 3(Loss) | true |
| simdjson (ondemand) | 767.959 | 0.233055 | 7008.59ms | 108313 | 320 | 3.14451e+07 | 134506 | 0.456068 | 3.22305 | 4(Loss) | true |
