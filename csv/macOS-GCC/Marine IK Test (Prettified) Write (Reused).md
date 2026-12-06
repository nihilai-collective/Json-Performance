
----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5803.79 | 1.00168 | 10023.2ms | 10018896 | 40 | 1.08777e+10 | 1.6463e+06 | 0.680771 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 3053.45 | 0.421877 | 10014.9ms | 9930228 | 40 | 6.84807e+09 | 3.10147e+06 | 8.44625 | -(Loss) | false |
| simdjson (reflection) | 266.592 | 1.18692 | 11013.5ms | 10018896 | 30 | 5.42886e+12 | 3.58405e+07 | 0.525903 | 3(Loss) | true |
