
----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1662.45 | 0.0675208 | 246.207ms | 4215 | 30 | 79.9644 | 2417.97 | 0.00137859 | 1.47281 | 1(Win) | true |
| simdjson (reflection) | 1578.42 | 0.221063 | 257.462ms | 4215 | 2560 | 81137.8 | 2546.69 | 0.0287681 | 1.5527 | 2(Loss) | true |
| Glaze | 989.311 | 0.0549957 | 416.276ms | 4215 | 30 | 149.799 | 4063.17 | 0.0147646 | 2.48729 | 3(Loss) | true |
