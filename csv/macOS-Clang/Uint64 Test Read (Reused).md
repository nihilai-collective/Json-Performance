
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1522.08 | 0.13547 | 86.4879ms | 1213 | 320 | 339.219 | 760.016 | 0.256326 | 1(Win) | true |
| Glaze | 793.648 | 0.176323 | 150.753ms | 1213 | 160 | 1056.82 | 1457.58 | 0.158829 | 2(Loss) | true |
| simdjson (ondemand) | 289.048 | 0.0409161 | 458.997ms | 1213 | 80 | 214.516 | 4002.12 | 0.0268679 | 3(Loss) | true |
