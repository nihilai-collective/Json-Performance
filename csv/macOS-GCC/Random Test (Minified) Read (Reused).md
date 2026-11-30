
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1533.14 | 1.09876 | 5151.14ms | 461466 | 160 | 1.59162e+09 | 287051 | 1.58257 | 1(Win) | true |
| Jsonifier (two-stage) | 1345.46 | 0.483836 | 5810.08ms | 461466 | 640 | 1.60293e+09 | 327092 | 0.0954173 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 948.316 | 0.922665 | 7524.56ms | 461466 | 160 | 2.93347e+09 | 464074 | 2.11995 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 935.453 | 0.454694 | 7836.63ms | 461466 | 640 | 2.92857e+09 | 470455 | 0.165134 | 3(Tie) | true |
| simdjson (ondemand) | 851.332 | 1.32013 | 8375.29ms | 461466 | 40 | 1.86284e+09 | 516941 | 2.77024 | 5(Loss) | true |
