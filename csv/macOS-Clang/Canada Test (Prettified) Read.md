
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1518.86 | 0.168065 | 5134.18ms | 5373214 | 80 | 2.57204e+09 | 3.37379e+06 | 0.14051 | 1(Win) | true |
| Jsonifier (two-stage) | 1425.33 | 0.0871609 | 5434.9ms | 5373214 | 80 | 7.85544e+08 | 3.59516e+06 | 0.313236 | 2(Loss) | true |
| simdjson (ondemand) | 1191.83 | 0.0773717 | 6501.83ms | 5373214 | 30 | 3.31988e+08 | 4.29951e+06 | 0.268591 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 1068.65 | 0.428605 | 6453.15ms | 5373214 | 40 | 1.68956e+10 | 4.79513e+06 | 6.22165 | -(Loss) | false |
