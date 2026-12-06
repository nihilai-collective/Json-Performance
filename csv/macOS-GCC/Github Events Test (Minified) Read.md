
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1464.42 | 0.516192 | 3874.12ms | 53331 | 30 | 964208 | 34730.7 | 1.33333 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1371.01 | 0.413604 | 4122.96ms | 53331 | 1280 | 3.0134e+07 | 37097 | 0.239337 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1349.23 | 1.47785 | 3772.67ms | 53331 | 40 | 1.2414e+07 | 37696 | 0.708024 | 2(Tie) | true |
| simdjson (reflection) | 1213.92 | 0.647099 | 4204.17ms | 53331 | 320 | 2.35218e+07 | 41897.6 | 1.789 | 4(Loss) | true |
| simdjson (ondemand) | 972.37 | 1.01712 | 4764.14ms | 53331 | 160 | 4.52853e+07 | 52305.6 | 2.81482 | 5(Loss) | true |
