
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1257.73 | 1.02972 | 6615.77ms | 5373214 | 80 | 1.40806e+11 | 4.07424e+06 | 1.42297 | 1(Win) | true |
| simdjson (reflection) DID NOT CONVERGE | 1135.18 | 0.751003 | 6211.3ms | 5373214 | 30 | 3.44778e+10 | 4.51407e+06 | 7.90338 | -(Loss) | false |
| simdjson (ondemand) | 1070.07 | 1.15353 | 7004.13ms | 5373214 | 30 | 9.15414e+10 | 4.78873e+06 | 0.550255 | 3(Loss) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1026.07 | 0.884169 | 7616.4ms | 5373214 | 30 | 5.84931e+10 | 4.99409e+06 | 1.97049 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1014.05 | 1.39062 | 7273.04ms | 5373214 | 30 | 1.48146e+11 | 5.05331e+06 | 0.135276 | 4(Tie) | true |
