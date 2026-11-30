
----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3322.25 | 0.230165 | 42.5581ms | 1213 | 30 | 19.269 | 348.2 | 0.200631 | 0.690025 | 1(Win) | true |
| simdjson (reflection) | 2443.55 | 0.0743615 | 58.6539ms | 1213 | 160 | 19.8288 | 473.413 | 0.095145 | 0.956533 | 2(Loss) | true |
| Glaze | 1341.73 | 0.0862342 | 97.5712ms | 1213 | 80 | 44.2222 | 862.175 | 0.101385 | 1.7857 | 3(Loss) | true |
