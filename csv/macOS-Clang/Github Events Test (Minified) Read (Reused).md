
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2141.08 | 0.315991 | 3036.46ms | 53331 | 2560 | 1.4424e+07 | 23754.6 | 2.78672 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1834.49 | 0.65018 | 3503.51ms | 53331 | 160 | 5.19893e+06 | 27724.5 | 0.190175 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1823.66 | 0.308745 | 3285.12ms | 53331 | 1280 | 9.49027e+06 | 27889.1 | 1.68632 | 2(Tie) | true |
| simdjson (ondemand) | 964.699 | 0.299146 | 5804.22ms | 53331 | 640 | 1.59193e+07 | 52721.5 | 0.530002 | 4(Loss) | true |
