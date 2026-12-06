
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1577.45 | 0.105991 | 4003.57ms | 56369 | 4890 | 6.37999e+06 | 34078.9 | 0.144194 | 1.56801 | 1(Win) | true |
| Jsonifier (two-stage) | 1211.42 | 0.11652 | 4992.45ms | 56369 | 2560 | 6.84425e+06 | 44375.6 | 0.00677762 | 2.04218 | 2(Loss) | true |
| Glaze | 1133.89 | 0.215203 | 5380.23ms | 56369 | 1280 | 1.33243e+07 | 47409.9 | 0.423141 | 2.18198 | 3(Loss) | true |
| simdjson (ondemand) | 894.545 | 0.305196 | 6565.19ms | 56369 | 320 | 1.07642e+07 | 60095 | 0.253123 | 2.76649 | 4(Loss) | true |
