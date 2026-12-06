
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 4390.7 | 1.5601 | 67.894ms | 2889 | 2560 | 245341 | 627.5 | 1.21222 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4388.95 | 1.11977 | 66.912ms | 2889 | 4890 | 241625 | 627.75 | 0.343621 | 1(Tie) | true |
| simdjson (reflection) | 3993.57 | 1.37359 | 74.2479ms | 2889 | 2560 | 229894 | 689.9 | 0.83309 | 3(Loss) | true |
| simdjson (ondemand) | 3802.33 | 1.25546 | 76.566ms | 2889 | 2560 | 211857 | 724.6 | 0.467033 | 4(Loss) | true |
| Glaze | 2680.04 | 0.264921 | 108.131ms | 2889 | 4890 | 36270.5 | 1028.03 | 0.307304 | 5(Loss) | true |
