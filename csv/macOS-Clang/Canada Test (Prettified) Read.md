
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1206.08 | 0.83118 | 6323.8ms | 5373214 | 40 | 4.98849e+10 | 4.24874e+06 | 1.55821 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1190.97 | 1.06729 | 6485.98ms | 5373214 | 40 | 8.43512e+10 | 4.30262e+06 | 0.0945501 | 1(Tie) | true |
| Glaze | 983.03 | 0.629979 | 8006ms | 5373214 | 80 | 8.62735e+10 | 5.21276e+06 | 0.951755 | 3(Loss) | true |
| simdjson (ondemand) | 922.977 | 0.79249 | 8446.65ms | 5373214 | 30 | 5.80758e+10 | 5.55192e+06 | 1.01104 | 4(Loss) | true |
