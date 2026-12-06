
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2139.64 | 0.271993 | 602.323ms | 11812 | 1280 | 262476 | 5264.8 | 0.159805 | 1(Win) | true |
| Jsonifier (two-stage) | 1618.13 | 0.213767 | 853.775ms | 11812 | 640 | 141736 | 6961.6 | 0.0229779 | 2(Loss) | true |
| simdjson (reflection) | 1367.29 | 0.250107 | 922.281ms | 11812 | 640 | 271745 | 8238.8 | 0.0631558 | 3(Loss) | true |
| Glaze | 1214.4 | 0.116449 | 1013.55ms | 11812 | 2560 | 298699 | 9276 | 0.131695 | 4(Loss) | true |
| simdjson (ondemand) | 832.118 | 0.103891 | 1437.43ms | 11812 | 2560 | 506378 | 13537.5 | 0.0391352 | 5(Loss) | true |
