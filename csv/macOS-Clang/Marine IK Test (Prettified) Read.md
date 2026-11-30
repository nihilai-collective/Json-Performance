
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1633.84 | 2.7037 | 6101.77ms | 7351818 | 30 | 4.03841e+11 | 4.29127e+06 | 0.563558 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | 1594.07 | 1.23618 | 6417.65ms | 7351818 | 30 | 8.8686e+10 | 4.39832e+06 | 5.80874 | -(Tie) | false |
| Glaze | 1229.22 | 0.926131 | 8706.54ms | 7351818 | 80 | 2.23235e+11 | 5.70379e+06 | 2.3642 | 3(Loss) | true |
| simdjson (ondemand) | 1183.23 | 1.04581 | 8959.87ms | 7351818 | 40 | 1.5361e+11 | 5.92552e+06 | 0.717717 | 4(Loss) | true |
