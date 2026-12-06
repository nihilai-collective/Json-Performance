
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1257.71 | 0.146535 | 75.8187ms | 905 | 4890 | 4944.55 | 686.227 | 0.310453 | 1(Win) | true |
| Jsonifier | 881.915 | 0.239559 | 83.1076ms | 905 | 80 | 439.702 | 978.638 | 0.0548931 | 2(Loss) | true |
| simdjson (ondemand) | 308.699 | 0.115324 | 283.502ms | 905 | 160 | 1663.36 | 2795.85 | 0.0362013 | 3(Loss) | true |
