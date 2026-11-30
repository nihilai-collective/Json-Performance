
----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1050.93 | 0.561338 | 193.736ms | 1997 | 2560 | 264911 | 1812.2 | 0.242211 | 1(Win) | true |
| simdjson (reflection) | 1020.24 | 0.541698 | 200.971ms | 1997 | 2560 | 261761 | 1866.7 | 0.770785 | 2(Loss) | true |
| Glaze | 654.019 | 0.573742 | 283.471ms | 1798 | 1280 | 289629 | 2621.8 | 0.129514 | 3(Loss) | true |
