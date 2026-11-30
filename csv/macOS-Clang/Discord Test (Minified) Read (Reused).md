
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2717.61 | 0.552259 | 2583.14ms | 56369 | 160 | 1.90948e+06 | 19781.3 | 0.723946 | 1(Win) | true |
| Glaze | 1654.88 | 0.307619 | 3662.38ms | 56369 | 1280 | 1.27816e+07 | 32484.4 | 1.15843 | 2(Loss) | true |
| Jsonifier (two-stage) | 1546.83 | 0.590662 | 3471.44ms | 56369 | 640 | 2.69683e+07 | 34753.4 | 0.966991 | 3(Loss) | true |
| simdjson (ondemand) | 692.062 | 1.22419 | 7885.5ms | 56369 | 80 | 7.23394e+07 | 77677.5 | 0.231667 | 4(Loss) | true |
