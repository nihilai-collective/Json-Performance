
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1189.95 | 1.02354 | 6587.39ms | 5373214 | 40 | 7.77109e+10 | 4.30632e+06 | 0.985416 | 2.08057 | 1(Win) | true |
| simdjson (ondemand) DID NOT CONVERGE | 454.893 | 0.446346 | 8007.21ms | 5373214 | 40 | 1.01124e+11 | 1.12648e+07 | 7.90655 | 5.4426 | -(Loss) | false |
