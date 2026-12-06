
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2481.89 | 0.314986 | 2307.1ms | 56369 | 1280 | 5.95811e+06 | 21660 | 0.345077 | 1(Win) | true |
| Glaze | 1862.76 | 0.186626 | 3156.28ms | 56369 | 1280 | 3.71296e+06 | 28859.1 | 0.22273 | 2(Loss) | true |
| Jsonifier (two-stage) | 1759.42 | 0.343944 | 3313.68ms | 56369 | 160 | 1.767e+06 | 30554.1 | 0.0630654 | 3(Loss) | true |
| simdjson (ondemand) | 706.361 | 0.252324 | 7583.78ms | 56369 | 2560 | 9.44023e+07 | 76105.1 | 0.697624 | 4(Loss) | true |
