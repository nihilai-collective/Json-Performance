
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1686.75 | 0.788015 | 6456.45ms | 7351818 | 80 | 8.58319e+10 | 4.15666e+06 | 0.616183 | 1(Win) | true |
| Jsonifier | 1562.75 | 0.744789 | 6485.49ms | 7351818 | 40 | 4.46621e+10 | 4.48648e+06 | 0.86401 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 1316.4 | 0.864476 | 8288.27ms | 7351818 | 40 | 8.47971e+10 | 5.32608e+06 | 7.88902 | -(Loss) | false |
| simdjson (ondemand) | 1190.03 | 0.618093 | 8923.58ms | 7351818 | 80 | 1.06089e+11 | 5.89163e+06 | 0.858649 | 4(Loss) | true |
