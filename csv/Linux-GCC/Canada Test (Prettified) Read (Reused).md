
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1929.28 | 0.112119 | 9453.57ms | 5373214 | 160 | 1.41891e+09 | 2.65607e+06 | 0.010054 | 1.28324 | 1(Win) | true |
| Jsonifier (two-stage) | 1869.56 | 0.189739 | 9622.88ms | 5373214 | 40 | 1.08184e+09 | 2.74091e+06 | 0.11668 | 1.32423 | 2(Loss) | true |
| simdjson (ondemand) | 1802.78 | 0.104973 | 10364.6ms | 5373214 | 30 | 2.6709e+08 | 2.84245e+06 | 0.352215 | 1.37329 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1711.74 | 0.569707 | 5072.45ms | 5373214 | 80 | 2.32694e+10 | 2.99361e+06 | 0.659476 | 1.44634 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1681.7 | 0.723541 | 5173.03ms | 5373214 | 40 | 1.94429e+10 | 3.0471e+06 | 0.174172 | 1.47218 | 4(Tie) | true |
