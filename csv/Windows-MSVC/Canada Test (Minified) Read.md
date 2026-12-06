
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 481.596 | 1.30581 | 6801.08ms | 2251027 | 30 | 1.01642e+11 | 4.45757e+06 | 0.22458 | 5.14078 | 1(Win) | true |
| Jsonifier (two-stage) | 417.846 | 1.06327 | 7715.47ms | 2251027 | 30 | 8.95228e+10 | 5.13765e+06 | 0.65646 | 5.92512 | 2(Loss) | true |
| simdjson (ondemand) | 181.936 | 0.975087 | 8328.63ms | 2251027 | 30 | 3.9713e+11 | 1.17995e+07 | 1.45273 | 13.608 | 3(Loss) | true |
| Glaze | 159.39 | 0.364068 | 9316.69ms | 2251027 | 30 | 7.21318e+10 | 1.34685e+07 | 1.34382 | 15.5332 | 4(Loss) | true |
