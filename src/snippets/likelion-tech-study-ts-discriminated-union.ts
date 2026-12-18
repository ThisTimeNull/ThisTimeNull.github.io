type TextError2 = {
    errorType: "TEXT";
    errorCode: string;
    errorMessage: string;
};
type ToastError2 = {
    errorType: "TOAST";
    errorCode: string;
    errorMessage: string;
    toastShowDuration: number;
}
type AlertError2 = {
    errorType: "ALERT";
    errorCode: string;
    errorMessage: string;
    onConfirm: () => void;
};

// "구현부"
type ErrorFeedbackType2 = TextError2 | ToastError2 | AlertError2;
